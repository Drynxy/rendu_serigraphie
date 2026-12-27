"""Mesure comparative du rendu VR-14. Lancer depuis la racine du dépôt."""
import argparse
import csv
import datetime
import json
import math
import os
from pathlib import Path
import platform
import shutil
import statistics
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]


def lire_sortie(texte, mode, images, chauffe):
    meta = [s.split(';') for s in texte.splitlines() if s.startswith('S4_META;')]
    if len(meta) != 1:
        raise ValueError('Métadonnées absentes ou ambiguës. Recompiler AtelierSerigraphie.')
    _, rendu, backend, vues, largeur, hauteur, prediction, n = meta[0]
    if (rendu, int(vues), prediction, int(n)) != (mode, 1 if mode == 'mono' else 2, '1', chauffe):
        raise ValueError('Configuration de rendu inattendue')
    valeurs = []
    for ligne in texte.splitlines():
        if not ligne.startswith('S4_FRAME;'):
            continue
        _, i, cpu, total = ligne.split(';')
        cpu, total = float(cpu), float(total)
        if int(i) != len(valeurs) + 1 or not (0 < cpu <= total and math.isfinite(total)):
            raise ValueError('Image absente ou durée invalide')
        valeurs.append((cpu, total))
    if len(valeurs) != images:
        raise ValueError(f'{len(valeurs)} mesures reçues sur {images}')
    return (backend, int(largeur), int(hauteur)), valeurs


def lancer(args):
    dossier = ROOT / 'Build' / 'Bin' / (args.config + '-Windows') / 'AtelierSerigraphie'
    exe = dossier / 'AtelierSerigraphie.exe'
    if not exe.exists():
        raise FileNotFoundError(exe)
    date = datetime.datetime.now().astimezone()
    sortie = ROOT / 'mesures' / 'semaine4' / (date.strftime('%Y%m%d-%H%M%S-%f') + '-' + args.phase)
    sortie.mkdir(parents=True)
    print(sortie, flush=True)
    param = dict(vars(args), date=date.isoformat(), machine=platform.node(),
                 systeme=platform.platform(), ipd_mm=64, prediction=True,
                 backend_demande=os.getenv('NK_GFX_BACKEND', 'auto'))
    fichier = sortie / 'parametres.json'
    fichier.write_text(json.dumps(param, indent=2), encoding='utf8')
    reference = None
    essais = {'mono': [], 'stereo': []}
    with tempfile.TemporaryDirectory(dir=ROOT / 'Build') as tmp, \
            (sortie / 'essais.csv').open('w', newline='') as f:
        shutil.copytree(ROOT / 'data', Path(tmp) / 'data')
        shutil.copytree(dossier / 'Resources', Path(tmp) / 'Resources')
        table = csv.writer(f)
        table.writerow(['paire','mode','backend','images','cpu_moy_ms','cpu_min_ms','cpu_max_ms',
                        'total_moy_ms','total_min_ms','total_max_ms','fps','echecs_EndFrame'])
        for mode in essais:
            (sortie / (mode + '.csv')).write_text('paire,image,cpu_ms,total_ms\n')
        for paire in range(1, args.paires + 1):
            for mode in (list(essais) if paire % 2 else list(reversed(essais))):
                commande = [str(exe), '--benchmark', '--' + mode, '--images', str(args.images),
                            '--chauffe', str(args.chauffe), '--ipd', '64']
                proc = subprocess.run(commande, cwd=tmp, stdout=subprocess.PIPE,
                                      stderr=subprocess.STDOUT, timeout=max(180, args.images + args.chauffe))
                texte = proc.stdout.decode(errors='replace')
                if proc.returncode:
                    raise RuntimeError(f'{mode} interrompu (code {proc.returncode})\n{texte[-1200:]}')
                config, valeurs = lire_sortie(texte, mode, args.images, args.chauffe)
                if reference is None:
                    reference = config
                    param.update(backend=config[0], largeur_oeil=config[1]/2, hauteur_oeil=config[2])
                    fichier.write_text(json.dumps(param, indent=2), encoding='utf8')
                if config != reference:
                    raise ValueError('Backend ou dimensions modifiés entre les essais')
                with (sortie / (mode + '.csv')).open('a', newline='') as brut:
                    csv.writer(brut).writerows((paire, i, a, b) for i,(a,b) in enumerate(valeurs,1))
                cpu, total = zip(*valeurs)
                a, b = statistics.fmean(cpu), statistics.fmean(total)
                essais[mode].append((a,b))
                # Le programme refuse toute série avec un échec EndFrame.
                table.writerow([paire, mode, config[0], len(cpu), a, min(cpu), max(cpu),
                                b, min(total), max(total), 1000/b, 0])
                f.flush()
                print(f'{paire} {mode} CPU {a:.4f} ms | total {b:.4f} ms | {1000/b:.2f} FPS', flush=True)
    with (sortie / 'synthese.csv').open('w', newline='') as f:
        table = csv.writer(f)
        table.writerow(['indicateur','mono_mediane_ms','stereo_mediane_ms','surcout_pct'])
        for i, nom in enumerate(('cpu', 'total')):
            m, s = [statistics.median(v[i] for v in essais[mode]) for mode in ('mono','stereo')]
            table.writerow([nom, m, s, 100*(s-m)/m])


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--config', choices=['Debug','Release'], default='Debug')
    parser.add_argument('--phase', choices=['validation','avant','apres'], default='validation')
    parser.add_argument('--paires', type=int, default=5)
    parser.add_argument('--images', type=int, default=1000)
    parser.add_argument('--chauffe', type=int, default=120)
    options = parser.parse_args()
    if options.paires < 1 or not 1 <= options.images <= 20000 or not 0 <= options.chauffe <= 20000:
        parser.error('Nombre de paires, images ou chauffe invalide')
    lancer(options)
