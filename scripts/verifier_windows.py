import argparse
import os
from pathlib import Path
import shutil
import subprocess
import sys


def verifier():
    parser = argparse.ArgumentParser(description="Compiler et tester l'atelier sous Windows x64.")
    parser.add_argument("--clang-bin", default=os.environ.get("VR14_LLVM_BIN"))
    parser.add_argument("--configuration", choices=("Debug", "Release"), default="Debug")
    parser.add_argument("--avec-rendu", action="store_true")
    args = parser.parse_args()
    racine = Path(__file__).resolve().parents[1]
    env = os.environ.copy()
    if args.clang_bin:
        dossier = Path(args.clang_bin).resolve(strict=True)
        env["PATH"] = str(dossier) + os.pathsep + env.get("PATH", "")
    clang = shutil.which("clang++", path=env.get("PATH"))
    if not clang:
        parser.error("Clang/MinGW manquant. Indiquez --clang-bin ou VR14_LLVM_BIN.")
    info = subprocess.check_output([clang, "--version"], env=env, text=True)
    print(info, flush=True)
    if "x86_64-w64-windows-gnu" not in info:
        parser.error("Le kit requiert Clang/MinGW Windows x64.")

    cibles = ["AtelierTests", "XRDiagnostic"]
    if args.avec_rendu:
        cibles.append("AtelierSerigraphie")
    for cible in cibles:
        subprocess.run([
            sys.executable, "-m", "Jenga", "build", "--target", cible,
            "--config", args.configuration, "--no-daemon",
        ], cwd=racine, env=env, check=True)
        exe = racine / "Build" / "Bin" / f"{args.configuration}-Windows" / cible / f"{cible}.exe"
        options = ["--images", "120"] if cible == "AtelierSerigraphie" else []
        print(f"Exécution de {exe}", flush=True)
        subprocess.run([str(exe), *options], executable=str(exe), cwd=racine, env=env, check=True)


if __name__ == "__main__":
    try:
        verifier()
    except subprocess.CalledProcessError as erreur:
        raise SystemExit(erreur.returncode) from None
