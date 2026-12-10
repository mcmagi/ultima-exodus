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

MOD_DIR                 equ "UPGRADE\UMOREE\"

MOD_NAME                db "Ultimore: Egypt",0
MOD_DEFAULT             db  0x00

; save files
SAVE_DIR                db  "PLAYER.UME",0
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
STR_PUB                 db 0x0a,"   Egyptian  ",0x0a,"   Liquors!!",0x0a,0
STR_ATLANTIS            db 0x0a,"ATLANTIS,",0x0a,"ever heard",0x0a,"of it?",0x0a,0
STR_VALLEY_OF_KINGS     db 0x0a,"Go to the Valley of Kings",0x0a,0
STR_CITY_MIRAGE         db "There find the",0x0a,"city Mirage of",0x0a,"Magics!!",0x0a,0
STR_ANUBIS              db "Anubis wields",0x0a,"the power of",0x0a,"EXODUS stop him",0x0a,"or he will kill!",0x0a,0
STR_EXOTICS             db "Lava holds the",0x0a,"exotic ways of",0x0a,"slaying evil",0x0a,"ones!",0x0a,0
STR_HALL_OF_ANUBIS      db "Moons hide the",0x0a,"Great Hall of",0x0a,"Anubis enter the",0x0a,"door!!",0x0a,0
STR_GROCER              db "Rameses Grub",0x0a,"House Food!",0x0a,0x0a,"Rations:",0x0a,"1 g.p. each.",0x0a,"How many would",0x0a,"you like? ",0
; TODO: possible bug with 0's in the middle
;STR_HEALER              db 0x0a,"Temple of RA",0x0a,"Holy Healings",0x0a,0,0," 1-Curing,",0x0a," 2-Healing,",0x0a," 3-Resurrection,",0x0a," 4-Recallings.",0x0a,"Your needs: ",0
;STR_WEAPON_SHOP         db 0x0a,"Nile Weaponry House!!",0x0a,0,0,0,0,0,0,0,0x0a,"List? ",0
;STR_ARMOUR_SHOP         db 0x0a,"Seti's Armours for Sale!!!",0,0x0a,0x0a,"List? ",0
STR_HEALER              db 0x0a,"Temple of RA",0x0a,"Holy Healings",0x0a," 1-Curing,",0x0a," 2-Healing,",0x0a," 3-Resurrection,",0x0a," 4-Recallings.",0x0a,"Your needs: ",0
STR_WEAPON_SHOP         db 0x0a,"Nile Weaponry House!!",0x0a,0x0a,"List? ",0
STR_ARMOUR_SHOP         db 0x0a,"Seti's Armours for Sale!!!",0x0a,0x0a,"List? ",0
STR_ORACLE              db 0x0a,"Isis: Goddess",0x0a,"of Aid!!",0x0a,0
STR_ORACLE_1            db "You'll need to",0x0a,"pay attention so",0x0a,"you'll know what",0x0a,"to see.",0x0a,0
STR_ORACLE_2            db "Anubis, Lord of",0x0a,"Death wishes to",0x0a,"rule this land",0x0a,"using EXODUS!",0x0a,0
STR_ORACLE_3            db "Card and Shrine",0x0a,"have uses here.",0x0a,"Seek Atlantis",0x0a,"and its depth!",0x0a,0
STR_ORACLE_4            db "Other lands",0x0a,"besides Egypt",0x0a,"must be",0x0a,"explored.",0x0a,0
STR_ORACLE_5            db "Lava hides an",0x0a,"exotic surprise",0x0a,"from those who",0x0a,"dig!!!!",0
STR_ORACLE_6            db "Only the fools,",0x0a,"or the wise go",0x0a,"to the gate of",0x0a,"the moon and",0x0a,"live.",0x0a,0
STR_ORACLE_7            db 0   ; missing?
STR_ORACLE_8            db "Anubis holds",0x0a,"EXODUS' island",0x0a,"in his iron",0x0a,"grip!!",0x0a,0
STR_ORACLE_9            db "To win you get",0x0a,"cards and",0x0a,"a ship. Any",0x0a,"ocean travel is",0x0a,"wise.",0
STR_ORACLE_10           db "Storms and all",0x0a,"will lead to the",0x0a,"Atlantean depths",0x0a,0
STR_STABLES             db 0x0a,0x0a,"Camel Drivers",0x0a,0
STR_STABLES_COST        db " camels cost",0x0a,0
STR_COMPLETION_1        db 0x0a,"Congratulations!",0x0a,"   Thou hast",0x0a,"   compleated",0x0a,"Ultimore-Egypt  ",0x0a,"       in",0x0a,0
STR_COMPLETION_5        db "Onward to ULTIMORES!",0

; string replacement lookup table
; offset of string in EXODUS.BIN -> address of new string
STRING_TABLE            dw  0x96a7,STR_PUB
                        dw  0x9752,STR_ATLANTIS
                        dw  0x9770,STR_VALLEY_OF_KINGS
                        dw  0x9793,STR_CITY_MIRAGE
                        dw  0x97be,STR_ANUBIS
                        dw  0x9800,STR_EXOTICS
                        dw  0x98d9,STR_HALL_OF_ANUBIS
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
                        dw  0xa1d9,STR_STABLES_COST
                        dw  0xa252,STR_COMPLETION_1
                        dw  0xa366,STR_COMPLETION_5
; number of entries in the table
STRING_TABLE_COUNT      dw  26


; core functions
include 'modcore.asm'
; far calls
include 'modfar.asm'
