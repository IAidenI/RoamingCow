# RoamingCow

Une petite vache en pixel art qui vit sur ta barre des tâches Windows.
Elle se balade, s'arrête, broute, et te répond d'un « MEUH » quand tu cliques dessus.

## Fonctionnalités

- **Vit au-dessus de la barre des tâches** : fenêtre transparente, toujours au premier plan, sans bouton dans la barre.
- **Fait sa vie toute seule** : elle marche vers un point au hasard, fait une pause, broute, puis repart.
- **Animations** : idle, marche, broutage et meuglement, 8 frames chacune.
- **Interaction** : un clic gauche et elle se tourne vers toi pour meugler, puis reprend là où elle en était.

## Prérequis

- Windows 10 / 11
- Un compilateur C++20 MinGW (par exemple [w64devkit](https://github.com/skeeto/w64devkit)) et `make`
- Python 3, uniquement pour régénérer les sprites

## Compilation

```bash
make            # build debug
make run        # build + lancement
make release    # build optimisé et statique
make clean
```

## Sprites

Les sprites sont dessinés en pixel art (taille native, 32×24 par frame) puis convertis en tableaux C++ par `png2hpp.py`.

```
assets/
├─ pxo/cow.pxo     # fichier source Pixelorama (calques, frames, tags)
├─ png/cow.png     # sprite sheet exportée depuis le .pxo : une ligne par animation
└─ json/cow.json   # taille des frames + animations (ligne, nombre de frames, fps)
```

Le `.pxo` est le « code source » du dessin : on l'ouvre dans [Pixelorama](https://orama-interactive.itch.io/pixelorama), on le modifie, puis on exporte la sprite sheet en `png/cow.png` (en taille réelle, sans marge entre les frames).

```json
{
    "frame_w": 32,
    "frame_h": 24,
    "anims": {
        "idle":    { "row": 0, "frames": 8, "fps": 6 },
        "grazing": { "row": 1, "frames": 8, "fps": 8 }
    }
}
```

Après modification d'un PNG ou d'un JSON :

```bash
pip install -r tools/requirements.txt
python tools/png2hpp.py   # génère headers/sprites.hpp
make
```

> [!WARNING]
> Lancer `png2hpp.py` **depuis la racine du projet**, et non depuis `tools/`. Le script cherche `assets/` et écrit `headers/sprites.hpp` à partir du dossier courant : lancé ailleurs, il ne trouvera pas les sprites.

Un PNG sans JSON est converti en un seul sprite. Le champ optionnel `spacing` gère les sprite sheets avec une marge entre les frames.

## Structure

```
RoamingCow/
├─ main.cpp                 # point d'entrée : crée la vache et lance la boucle de messages
├─ Makefile
├─ headers/
│  ├─ desktop_pet.hpp       # classe de base : fenêtre Win32, timers, rendu
│  ├─ cow.hpp               # la vache : états, animations, déplacements
│  ├─ render.hpp            # draw_sprite (agrandissement + miroir)
│  ├─ sprite.hpp            # template Sprite<W, H>
│  ├─ types.hpp             # Position, Size, constantes communes
│  └─ sprites.hpp           # Généré par png2hpp.py, ne pas modifier à la main
├─ sources/
│  ├─ desktop_pet.cpp
│  └─ cow.cpp
├─ assets/
│  ├─ pxo/                  # fichiers sources Pixelorama
│  ├─ png/                  # sprite sheets exportées
│  └─ json/                 # métadonnées des animations
└─ tools/
   ├─ png2hpp.py            # convertisseur PNG + JSON -> headers/sprites.hpp
   └─ requirements.txt
```

- **`DesktopPet`** : classe de base qui gère la fenêtre Win32 (création, timers, double buffering, transparence).
- **`Cow`** : la logique de la vache (machine à états, déplacements, animations, réactions).

Pour créer un autre animal, il suffit d'hériter de `DesktopPet` et de définir `draw()` et `on_timer()`.
