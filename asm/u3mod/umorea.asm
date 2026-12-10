; SOSARIA.ASM
; Author: Michael C. Maggio
;
; A data 'module' that describes the map files, save files, and locations of
; points of interest in Sosaria Mod (Lands of Lord British).

; jump locations
include 'modjmp.asm'

;
; === MOD DATA ===
;

MOD_DIR                 equ "UPGRADE\UMOREA\"

MOD_NAME                db "Ultimore: A World Divided",0
MOD_DEFAULT             db  0x00

; save files
SAVE_DIR                db  "PLAYER.UMA",0
SAVE_PARTY              db  "PARTY.ULT",0
SAVE_ROSTER             db  "ROSTER.ULT",0

; world map (save and master)
MAP_WORLD               db  "SOSARIA.ULT",0
MAP_WORLD_MASTER        db  MOD_DIR,"SOSARIA.ULT",0

; whirlpool/ambrosia map
MAP_WHIRLPOOL           db  MOD_DIR,"AMBROSIA.ULT",0

; poi files
MAP_CASTLE_BRITISH      db  MOD_DIR,"BRITISH.ULT",0
MAP_CASTLE_DEATH        db  MOD_DIR,"EXODUS.ULT",0
MAP_TOWN_BRITAIN        db  MOD_DIR,"LCB.ULT",0
MAP_TOWN_MOON           db  MOD_DIR,"MOON.ULT",0
MAP_TOWN_YEW            db  MOD_DIR,"YEW.ULT",0
MAP_TOWN_MONTOR_EAST    db  MOD_DIR,"MONTOR_E.ULT",0
MAP_TOWN_MONTOR_WEST    db  MOD_DIR,"MONTOR_W.ULT",0
MAP_TOWN_GREY           db  MOD_DIR,"GREY.ULT",0
MAP_TOWN_DAWN           db  MOD_DIR,"DAWN.ULT",0
MAP_TOWN_DEVIL_GUARD    db  MOD_DIR,"DEVIL.ULT",0
MAP_TOWN_FAWN           db  MOD_DIR,"FAWN.ULT",0
MAP_TOWN_DEATH_GULCH    db  MOD_DIR,"DEATH.ULT",0
MAP_DUNG_DOOM           db  MOD_DIR,"M.ULT",0
MAP_DUNG_FIRE           db  MOD_DIR,"FIRE.ULT",0
MAP_DUNG_TIME           db  MOD_DIR,"TIME.ULT",0
MAP_DUNG_SNAKE          db  MOD_DIR,"P.ULT",0
MAP_DUNG_PERINIAN       db  MOD_DIR,"PERINIAN.ULT",0
MAP_DUNG_MINES          db  MOD_DIR,"MINE.ULT",0
MAP_DUNG_DARDINS        db  MOD_DIR,"DARDIN.ULT",0

; poi filename table
MAP_POI_TABLE           dw  MAP_CASTLE_BRITISH,MAP_CASTLE_DEATH
                        dw  MAP_TOWN_BRITAIN,MAP_TOWN_MOON,MAP_TOWN_YEW,MAP_TOWN_MONTOR_EAST
                        dw  MAP_TOWN_MONTOR_WEST,MAP_TOWN_GREY,MAP_TOWN_DAWN
                        dw  MAP_TOWN_DEVIL_GUARD,MAP_TOWN_FAWN,MAP_TOWN_DEATH_GULCH
                        dw  MAP_DUNG_DOOM,MAP_DUNG_FIRE,MAP_DUNG_TIME,MAP_DUNG_SNAKE
                        dw  MAP_DUNG_PERINIAN,MAP_DUNG_MINES,MAP_DUNG_DARDINS

; number of enter-able points of interest on world map
NUM_POI                 dw  0x0013

; poi x/y coordinate table
XY_POI_TABLE            db  0x2d,0x12   ; Castle of Lord British
                        db  0x0a,0x35   ; Castle of Death
                        db  0x2e,0x13   ; Britain
                        db  0x06,0x0d   ; Moon
                        db  0x22,0x10   ; Yew
                        db  0x31,0x3a   ; Montor East
                        db  0x2f,0x3a   ; Montor West
                        db  0x07,0x2c   ; Grey
                        db  0x25,0x35   ; Dawn
                        db  0x12,0x1f   ; Devil Guard
                        db  0x1e,0x02   ; Fawn
                        db  0x38,0x1f   ; Death Gulch
                        db  0x13,0x39   ; Dungeon of Doom
                        db  0x31,0x22   ; Dungeon of Fire
                        db  0x3a,0x1e   ; Dungeon of Time
                        db  0x3a,0x2c   ; Dungeon of the Snake
                        db  0x38,0x06   ; Perinian Depths
                        db  0x09,0x1c   ; Mines of Morinia
                        db  0x2e,0x07   ; Dardin's Pit

; moongate x/y coordinate table
XY_MOONGATE_TABLE       db  0x08,0x08
                        db  0x39,0x2e
                        db  0x0f,0x1b
                        db  0x24,0x3a
                        db  0x0f,0x1d
                        db  0x0c,0x37
                        db  0x1f,0x1f
                        db  0x3a,0x1f

; index into table of town appearing on twin new moons
IDX_NEW_MOONS_TOWN      db  0x08

; index into table of Castle Death (plays Exodus music)
IDX_CASTLE_DEATH        db  0x01

; index into table of Town where <Pray> is to be used (Circle of Light)
IDX_TOWN_PRAY           db  0x04

; x/y coordinates of location to <Pray> within said town
XY_PRAY                 db  0x30,0x30

; x/y coordinates of starting position
XY_START                db  0x2c,0x14

; x/y coordinates for evocare teleport
XY_TELEPORT             db  0x0a,0x38
                        db  0x0a,0x3b

; x/y coordinates for exotics
XY_EXOTIC_WEAPON        db  0x21,0x03
XY_EXOTIC_ARMOR         db  0x13,0x2c

; string replacements
STR_PUB                 db 0x0a,"Harley's Olde",0x0a,"English Pub!",0x0a,0
STR_SHRINARIUM          db 0x0a,"The new",0x0a,"Shrinarium -",0x0a,"Find! ",0x0a,0
STR_CORDON_BLEU         db 0x0a,"At new moon go",0x0a,"to Cordon Bleu!",0x0a,0
STR_DNG_FLAME           db "Seek ye the",0x0a,"Dungeon of Flame",0x0a,"for Powers of",0x0a,"Passage!!",0x0a,0
STR_SNAKE_WORD          db "A new word is",0x0a,"what you need",0x0a,"with the snake!!",0x0a,0
STR_EXODUS_OPPOSITE     db "When ye visit",0x0a,"EXODUS Castle do",0x0a,"the opposite of",0x0a,"what it say!",0x0a,0
STR_GROCER              db " FOOD CIRCUS -",0x0a,"LO Prices",0x0a,0x0a,"Rations:",0x0a,"1 g.p. each.",0x0a,"How many would",0x0a,"you like? ",0
STR_HEALER              db 0x0a,"Doctor Kildare's",0x0a,"Operations:",0x0a," 1-Curing,",0x0a," 2-Healing,",0x0a," 3-Resurrection,",0x0a," 4-Recallings.",0x0a,"Your needs: ",0
STR_WEAPON_SHOP         db 0x0a,"Willie's World",0x0a,"of Weaponry!!",0x0a,0x0a,"List? ",0
STR_ARMOUR_SHOP         db 0x0a,"Dave's Armoury",0x0a,"            ",0x0a,0x0a,"List? ",0
STR_ORACLE              db 0x0a,"    Seer of the Soul",0x0a,0
STR_ORACLE_1            db "My knowledge",0x0a,"spans time,",0x0a,"space and",0x0a,"Eldritch Magic!",0x0a,0
STR_ORACLE_2            db "The mighty one",0x0a,"holds Sosaria in",0x0a,"his grasp! He",0x0a,"has power!",0x0a,0
STR_ORACLE_3            db "This power is in",0x0a,"the form of the",0x0a,"evil one,EXODUS!",0x0a,0
STR_ORACLE_4            db "Go to the place",0x0a,"of fire and get",0x0a,"the Mark of",0x0a,"Force",0x0a,0
STR_ORACLE_5            db "Only one dungeon",0x0a,"has the rod of",0x0a,"Force in its",0x0a,"hall!",0x0a,0
STR_ORACLE_6            db "It is said that",0x0a,"Maxman can leave",0x0a,"his body!!",0x0a,0
STR_ORACLE_7            db "The cards still",0x0a,"will deprogram",0x0a,"the might EXODUS",0x0a,",in shrines!",0x0a,0
STR_ORACLE_8            db "Cordon Bleu",0x0a,"will appear when",0x0a,"the moons rise",0x0a,"new!!",0x0a,0
STR_ORACLE_9            db "Look for it in",0x0a,"southern forests",0x0a,"at mountainouse",0x0a,"places!!!",0x0a,0
STR_ORACLE_10           db "In EXODUS's",0x0a,"Castle, the rule",0x0a,"is do the",0x0a,"opposite!!!",0x0a,0
STR_STABLES             db 0x0a,0x0a,"Big Al's Horses:",0x0a,0x0a,0
STR_COMPLETION_1        db 0x0a,"Congratulations!",0x0a,"   Thou hast",0x0a,"   compleated",0x0a,"A World Divided ",0x0a,"       in",0x0a,0
STR_COMPLETION_2        db "was vanquished again",0
STR_COMPLETION_3        db "from us.    What now",0
STR_COMPLETION_4        db "be another Ultimore!",0
STR_COMPLETION_5        db "Onward to Ultimore2!",0
STR_GUILD_SHOP          db "Thieves Corner:",0x0a," Keys      50gp",0x0a," Torches    6gp",0x0a," Powders   90gp",0x0a," Gems      75gp",0x0a,"Your needs:",0x0a,0

; string replacement lookup table
; offset of string in EXODUS.BIN -> address of new string
STRING_TABLE            dw  0x96a7,STR_PUB
                        dw  0x9752,STR_SHRINARIUM
                        dw  0x9770,STR_CORDON_BLEU
                        dw  0x97be,STR_DNG_FLAME
                        dw  0x98d9,STR_SNAKE_WORD
                        dw  0x9916,STR_EXODUS_OPPOSITE
                        dw  0x998d,STR_GROCER
                        dw  0x9a06,STR_HEALER
                        dw  0x9c25,STR_WEAPON_SHOP
                        dw  0x9e3b,STR_ARMOUR_SHOP
                        dw  0x9edf,STR_ORACLE
                        dw  0x9f22,STR_ORACLE_1
                        dw  0x9f5e,STR_ORACLE_2
                        dw  0x9f9c,STR_ORACLE_3
                        dw  0x9fda,STR_ORACLE_4
                        dw  0xa019,STR_ORACLE_5
                        dw  0xa052,STR_ORACLE_6
                        dw  0xa089,STR_ORACLE_7
                        dw  0xa0cd,STR_ORACLE_8
                        dw  0xa105,STR_ORACLE_9
                        dw  0xa144,STR_ORACLE_10
                        dw  0xa1c4,STR_STABLES
                        dw  0xa252,STR_COMPLETION_1
                        dw  0xa2fd,STR_COMPLETION_2
                        dw  0xa312,STR_COMPLETION_3
                        dw  0xa351,STR_COMPLETION_4
                        dw  0xa366,STR_COMPLETION_5
                        dw  0xa3b3,STR_GUILD_SHOP
; number of entries in the table
STRING_TABLE_COUNT      dw  28


; core functions
include 'modcore.asm'
; far calls
include 'modfar.asm'
