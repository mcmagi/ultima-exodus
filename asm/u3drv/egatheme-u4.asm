; EGATHEME-U4.ASM
; Author: Michael C. Maggio
;
; GFX.DAT file for Ultima IV Theme

MOONGATE_STYLE          db      0x00    ; 0 = no animation
MOONGATE_TICKS          db      0x00    ; not a sprite
EXODUS_STYLE            db      0x0f    ; 16 sprite tiles
EXODUS_TICKS            db      0x02    ; # of ticks b/w sprite tiles
ENDGAME_MASK            dw      0x0e0e,0x0c0c,0x0909,0x0e0e,0x0909,0x0505,0x0606
BORDER_COLOR            db      0x09    ; light blue border
BORDER_EDGE_COLOR       db      0x0f    ; white edge
LORDBRIT_COLOR          db      0x0b    ; light cyan