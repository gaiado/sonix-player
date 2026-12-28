# Breeze icons

The drawings the Breeze style (Appearance > Style) uses in place of the
player's own. `tools/svg_to_lvgl.py` turns them into
`src/gui/shell/icons_breeze.c`; its `BREEZE` and `BREEZE_COLOR` tables say which
one stands in for which icon.

Everything here except `sonix/` is copied unmodified from
[breeze-icons](https://invent.kde.org/frameworks/breeze-icons), under the same
folder names. Copyright 2014 Uri Herrera, 2020 Noah Davis, 2020 Niccolò
Venerandi, and the other KDE contributors. License: GNU Lesser General Public
License, version 3 or later, with the KDE e.V. clause.

`sonix/` holds what Breeze has no drawing for, in the manner of the rest: the
battery's shell, which has to match the level drawn inside it, and the audiobook
jumps.
