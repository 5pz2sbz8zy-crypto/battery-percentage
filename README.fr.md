# Battery Percentage

Par Soupla · Version 1.0.1 · [English](README.md)

Affiche une estimation du pourcentage de batterie à côté de son icône dans les menus natifs et sur l'écran de lecture.

## Fonctionnalités

- Pourcentage de batterie dans la barre de statut.
- Compatibilité avec les modes clair et sombre.
- Lissage du niveau de batterie sur 60 secondes maximum.
- Compatibilité avec la recharge et la lecture musicale.
- Réduction automatique des titres de menus trop longs.
- Activation et désactivation dans Réglages > Appearance > Battery %.
- Conservation du réglage et activation sans redémarrage.
- Icône de réglage native avec effet de reflet.

## Captures d'écran

| Mode clair | Mode sombre |
| :---: | :---: |
| ![Mode clair](screenshots/menu-light.png) | ![Mode sombre](screenshots/menu-dark.png) |
| **Réglages - Mode clair** | **Réglages - Mode sombre** |
| ![Réglages](screenshots/settings.png) | ![Réglages sombres](screenshots/settings-dark.png) |
| **Écran de lecture** | |
| ![Lecture](screenshots/now-playing.png) | |

## Compatibilité

Testé sur iPod Classic 6G sous RepriseOS 0.5.3 avec Appearance 0.1.7.

Les autres modèles d'iPod et les écrans des extensions tierces n'ont pas encore été validés.

Le pourcentage affiché est une estimation, et non une mesure étalonnée.

## Téléchargement

[Télécharger Battery Percentage v1.0.0](https://github.com/5pz2sbz8zy-crypto/battery-percentage/releases/latest)

## Installation

1. Télécharger `battery.rvx`.
2. Copier le fichier dans `/Reprise/Extensions/` sur l'iPod.
3. Redémarrer l'iPod.

Pour désinstaller l'extension, supprimer le fichier puis redémarrer.

## Compilation

Utiliser le SDK RVX de RepriseOS 0.5.3 et le compilateur ARM GNU. Dans MSYS2 MSYS, avec le compilateur installé dans UCRT64 :

```sh
export PATH="/ucrt64/bin:$PATH"
make SDK=/c/RepriseOS/repriseos-0.5.3/rvx-sdk CROSS_COMPILE=arm-none-eabi-
```
## Développement et assistance par IA

Cette extension a été développée par Soupla avec l'assistance de ChatGPT d'OpenAI pour la génération du code, le débogage, la recherche technique et la documentation.

Toutes les fonctionnalités ont été testées et validées par Soupla sur un véritable iPod Classic de 6e génération.

## Licence

GPL-3.0-only.

Développé par Soupla.
