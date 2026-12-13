# Mesures VR-14

## Cadence du simulateur

Compiler en Debug ou Release et garder la même configuration pour tout le relevé. Exécuter la même scène deux fois par backend, avec le même IPD et la même pose. Une première exécution peut servir à chauffer les caches. Vérifier que le journal confirme le backend demandé et que `echecs_EndFrame` vaut zéro.

```powershell
$env:NK_GFX_BACKEND = 'opengl'
& .\Build\Bin\Debug-Windows\AtelierSerigraphie\AtelierSerigraphie.exe --images 300 --ipd 64
& .\Build\Bin\Debug-Windows\AtelierSerigraphie\AtelierSerigraphie.exe --images 300 --ipd 64 --sans-prediction
```

Reprendre avec un deuxième backend disponible. La valeur `moyenne_ms` englobe la boucle du simulateur et la présentation des images. C'est un relevé de cadence de bout en bout. Il faut un protocole distinct pour mesurer le coût GPU de la stéréo et l'effet d'une optimisation.

| Machine et date | Build | Backend demandé / obtenu | Prédiction | Images | Moyenne (ms) | Validation |
|---|---|---|---|---:|---:|---|
| PC de développement Windows x64, 13/12/2026 | Debug | OpenGL / OpenGL | Active | 30 | 16,538 | 0 échec EndFrame |
| PC de développement Windows x64, 13/12/2026 | Debug | OpenGL / OpenGL | Inactive | 30 | 16,394 | 0 échec EndFrame |
| PC de développement Windows x64, 13/12/2026 | Debug | DirectX 11 / DirectX 11 | Active | 30 | 63,802 | 0 échec EndFrame |
| PC de développement Windows x64, 13/12/2026 | Debug | DirectX 11 / DirectX 11 | Inactive | 30 | 52,954 | 0 échec EndFrame |

Relevés courts effectués sur le ZIP extrait dans un dossier temporaire, avec un IPD de 64 mm. Répéter avec davantage d'images et plusieurs essais pour tirer une conclusion sur la cadence.

## Cotes

Mesures au mètre ruban et emplacement des photos dans [le plan](docs/PIECE.md). Les tests de géométrie vérifient les axes et les dimensions des ouvertures générées. L'écart visuel dans le simulateur est à contrôler avec la règle de 1 m.

## Relevé d'atelier conservé

Le relevé initial de **10 s** concernait le temps d'exposition de sérigraphie. Il est distinct du temps d'image de l'application VR.
