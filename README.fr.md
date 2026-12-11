# Battery Percentage

Par Soupla · Version 1.0.0 · [English](README.md)

Affiche une estimation du pourcentage de batterie à côté de son icône dans les menus natifs et sur l'écran de lecture. Lissage sur 60 secondes maximum, modes clair et sombre, recharge et réduction automatique des titres longs. Activation dans Réglages > Appearance > Battery % (directement dans Réglages si Appearance est indisponible).

Testé sur iPod Classic 6G sous RepriseOS 0.5.3 avec Appearance 0.1.7. Les autres modèles et écrans tiers ne sont pas validés ; Cover Grid n'affiche pas le pourcentage. La valeur est une estimation, non une mesure étalonnée.

## Compilation

Utiliser le SDK RVX de RepriseOS 0.5.3 et le compilateur ARM GNU. Dans MSYS2 MSYS, avec le compilateur installé dans UCRT64 :

```sh
export PATH="/ucrt64/bin:$PATH"
make SDK=/c/RepriseOS/repriseos-0.5.3/rvx-sdk CROSS_COMPILE=arm-none-eabi-
```

## Installation

Copier `build/battery.rvx` dans `/Reprise/Extensions/` sur l'iPod, remplacer l'ancienne version et redémarrer. Pour désinstaller, supprimer le fichier puis redémarrer.

Licence : GPL-3.0-only.
