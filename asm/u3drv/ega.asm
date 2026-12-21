; EGA.ASM
; Author: Michael C. Maggio
;
; Ultima 3 Upgrade EGA driver.  Despite the name, it does not use any EGA video
; modes instead uses VGA video mode 0x13.  Emulates EGA by limiting video output
; to 16 colors.  EGA data is packed with two pixels per byte and therefore must
; be unpacked to one pixel per byte before outputting to the video buffer at 
; segment address A000.

; ===== start jumps into code here =====
include 'vidjmp.asm'


; ===== data here =====

CHARSET_FILE    db      "UPGRADE\CHARSET.EGA",0
SHAPES_FILE     db      "UPGRADE\SHAPES.EGA",0
MOONS_FILE      db      "UPGRADE\MOONS.EGA",0
BLANK_FILE      db      "UPGRADE\BLANK.EGA",0
EXOD_FILE       db      "UPGRADE\EXOD.EGA",0
ANIMATE_FILE    db      "UPGRADE\ANIMATE.EGA",0
THEME_PREFIX	db		"UPGRADE\EGATHEME.",0
GFX_DATA_FILE   db      "UPGRADE\GFX.DAT",0
MOONGATE_FILE   db      "UPGRADE\MOONGATE.EGA",0
EXODUS_FILE     db      "UPGRADE\EXODUS.EGA",0
MOONGATE_IDX    db      0       ; sprite index
MOONGATE_CTR    db      0       ; animation tick counter
EXODUS_IDX      db      0       ; sprite index
EXODUS_CTR      db      0       ; animation tick counter
VIDEO_SEGMENT   dw      0x0a000
DRIVER_INIT     db      0
CHARSET_ADDR    dd      0
SHAPES_ADDR     dd      0
MOONS_ADDR      dd      0
BLANK_ADDR      dd      0
EXOD_ADDR       dd      0
ANIMATE_ADDR    dd      0
MOONGATE_ADDR   dd      0
EXODUS_ADDR     dd      0
TEMP_ADDR       dd      0

GFX_DATA_SIZE           equ     21      ; 21 bytes
GFX_DATA:
MOONGATE_STYLE          db      0x01    ; 0 = no animation, 1 = scroll; 2+ = # of sprites
MOONGATE_TICKS          db      0x00    ; if sprite, how many ticks between animation frames
EXODUS_STYLE            db      0x0f    ; 0/1 = no animation; 2+ = # of sprites
EXODUS_TICKS            db      0x02    ; if sprite, how many ticks between animation frames
ENDGAME_MASK            dw      0x0e0e,0x0c0c,0x0909,0x0e0e,0x0909,0x0505,0x0606
BORDER_COLOR            db      0x09    ; 0x09 = light blue
BORDER_EDGE_COLOR       db      0x09    ; 0x09 = light blue (same by default)
LORDBRIT_COLOR          db      0x0b    ; 0x0b = light cyan


; ===== video driver functions here =====

INIT_DRIVER:
    pushf
    push ax

    ; don't reinitialize driver
    cmp [DRIVER_INIT],0x01
    jz INIT_DRIVER_DONE

    ; set vga video mode
    mov ah,0x00
    mov al,0x13
    int 0x10

    ; load and replace any theme-specific data
    call LOAD_GFX_DATA_FILE

    ; initialization of cursor is in game code

    mov [DRIVER_INIT],0x01

  INIT_DRIVER_DONE:
    pop ax
    popf
    ret


CLOSE_DRIVER:
    pushf
    push bx

    ; free shapes
    lea bx,[SHAPES_ADDR]
    call FREE_GRAPHIC_FILE

    ; free charset
    lea bx,[CHARSET_ADDR]
    call FREE_GRAPHIC_FILE

    ; free moons
    lea bx,[MOONS_ADDR]
    call FREE_GRAPHIC_FILE

    ; free blank image
    lea bx,[BLANK_ADDR]
    call FREE_GRAPHIC_FILE

    ; free exodus image
    lea bx,[EXOD_ADDR]
    call FREE_GRAPHIC_FILE

    ; free intro animation
    lea bx,[ANIMATE_ADDR]
    call FREE_GRAPHIC_FILE

    ; free moongate sprites
    lea bx,[MOONGATE_ADDR]
    call FREE_GRAPHIC_FILE

    ; free exodus sprites
    lea bx,[EXODUS_ADDR]
    call FREE_GRAPHIC_FILE


    pop bx
    popf
    ret


; no buffer in EGA mode
FLUSH_GAME_MAP:
    ret


; ===== gem functions =====

; Outputs pixels to the appropriate location on the peer gem window
; for a given map object.
DRAW_GEM_BLOCK:
    ; parameters:
    ;  al = map object
    ;  cl = map column
    ;  ch = map row

    pushf
    push ax
    push dx

    ; Here were determine color information based on the map object.
    ; Each nybble of ah represents a color to "dither" to the output block.

    ; default object color is light grey
    mov ah,0x77

  DRAW_GEM_WATER:
    cmp al,0x00
    jnz DRAW_GEM_GRASS

    ; found water tile (blue)
    mov ah,0x11
    jmp DRAW_GEM_DONE

  DRAW_GEM_GRASS:
    cmp al,0x04
    jnz DRAW_GEM_BRUSH

    ; found grass tile (dithered black & green)
    mov ah,0x02
    jmp DRAW_GEM_DONE

  DRAW_GEM_BRUSH:
    cmp al,0x08
    jnz DRAW_GEM_FOREST

    ; found brush tile (green)
    mov ah,0x22
    jmp DRAW_GEM_DONE

  DRAW_GEM_FOREST:
    cmp al,0x0c
    jnz DRAW_GEM_MOUNTAINS

    ; found forest tile (dithered green & light green)
    mov ah,0x2a
    jmp DRAW_GEM_DONE

  DRAW_GEM_MOUNTAINS:
    cmp al,0x10
    jnz DRAW_GEM_BRICK

    ; found mountains tile (brown)
    mov ah,0x66
    jmp DRAW_GEM_DONE

  DRAW_GEM_BRICK:
    cmp al,0x20
    jnz DRAW_GEM_FORCE

    ; found brick tile (dithered black & red)
    mov ah,0x04
    jmp DRAW_GEM_DONE

  DRAW_GEM_FORCE:
    cmp al,0x80
    jnz DRAW_GEM_LAVA

    ; found force field tile (yellow)
    mov ah,0xee
    jmp DRAW_GEM_DONE

  DRAW_GEM_LAVA:
    cmp al,0x84
    jnz DRAW_GEM_WALL

    ; found lava tile (red)
    mov ah,0x44
    jmp DRAW_GEM_DONE

  DRAW_GEM_WALL:
    cmp al,0x8c
    jnz DRAW_GEM_DONE

    ; found wall tile (white)
    mov ah,0xff

  DRAW_GEM_DONE:
    ; call write_gem_block(ah,cl,ch)
    call WRITE_GEM_BLOCK

    pop dx
    pop ax
    popf
    ret


; Cycle order is as follows:
;  step 0, ah=00
;  step 1, ah=cc
;  repeat...
CYCLE_GEM_BLOCK:
    ; parameters:
    ;  al = step (0-3)
    ;  cl = map column
    ;  ch = map row

    pushf
    push ax

    ; get even or odd step
    and al,0x01

    ; color is either 00 or cc
    mov ah,0xcc
    mul ah

    ; set ah = color
    mov ah,al
    call WRITE_GEM_BLOCK

    pop ax
    popf
    ret


; Outputs all four pixels of a gem block.  Each 4-pixel block represents
; a tile on the map.
WRITE_GEM_BLOCK:
    ; parameters:
    ;  ah = color to write
    ;  cl = map column
    ;  ch = map row

    ; store
    push ax
    push bx
    push cx
    push dx
    push es

    ; get video segment
    mov es,[VIDEO_SEGMENT]

    ; cl *= 2, ch *= 2 (each gem object is a 2x2 block)
    shl cl,1
    shl ch,1

    ; cl += 20, ch += 20 (offset to col 20, row 20 of screen)
    add ch,0x20
    add cl,0x20

    ; we need ax for multiplication for a sec...
    push ax

    ; set ax = row
    mov al,ch
    mov ah,0x00

    ; ax *= 0140h (320 dec) - offset of row in video segment
    mov dx,0x0140
    mul dx

    ; set bx = ax
    mov bx,ax

    ; ok, restore it back to the color data that was input
    pop ax

    ; bx += cl - add column position to video data offset
    ; (have to figure bl/bh separately so be sure to add carry)
    add bl,cl
    adc bh,0x00

    ; unpack color information
    mov al,ah
    call UNPACK_EGA_VIDEO_DATA

    ; toggle top row into video buffer
    xor [es:bx],ax

    ; toggle bottom row into video buffer
    xchg al,ah
    xor [es:bx+0x0140],ax

    ; restore and return
    pop es
    pop dx
    pop cx
    pop bx
    pop ax
    ret


; ===== border functions =====

DRAW_GAME_BORDER:
    pushf
    push ax
    push bx
    push cx
    push dx

    ; this doesn't seem necessary...
    mov ax,0x0000

    ; clear the screen
    call CLEAR_SCREEN

    ; set color = 0909 (two light blue pixels)
    mov al,[BORDER_COLOR]
    mov ah,al

    ; draw left border of game map (row 0x00, column 0x00)
    mov bx,0x0000
    mov dl,0x00
    mov cx,0x0018
    call DRAW_VERTICAL_BORDER

    ; draw right border of game map (row 0x00, column 0xb8)
    mov bx,0x00b8
    mov dl,0x00
    mov cx,0x0018
    call DRAW_VERTICAL_BORDER

    ; draw top border of game map (row 0x00, column 0x00)
    mov bx,0x0000
    mov dl,0x00
    mov cx,0x0018
    call DRAW_HORIZONTAL_BORDER

    ; draw bottom border of game map (row 0xb8, column 0x00)
    mov bx,0x0000
    mov dl,0xb8
    mov cx,0x0018
    call DRAW_HORIZONTAL_BORDER

    ; draw party frame top border (row 0x00, column 0xc0)
    mov bx,0x00c0
    mov dl,0x00
    mov cx,0x0011
    call DRAW_HORIZONTAL_BORDER

    ; draw party frame first divider (row 0x20, column 0xc0)
    mov bx,0x00c0
    mov dl,0x20
    mov cx,0x0011
    call DRAW_HORIZONTAL_BORDER

    ; draw party frame second divider (row 0x40, column 0xc0)
    mov bx,0x00c0
    mov dl,0x40
    mov cx,0x0011
    call DRAW_HORIZONTAL_BORDER

    ; draw party frame third divider (row 0x60, column 0xc0)
    mov bx,0x00c0
    mov dl,0x60
    mov cx,0x0011
    call DRAW_HORIZONTAL_BORDER

    ; draw party frame bottom border (row 0x80, column 0xc0)
    mov bx,0x00c0
    mov dl,0x80
    mov cx,0x0011
    call DRAW_HORIZONTAL_BORDER

    ; draw party frame right border (row 0, column 138)
    mov bx,0x0138
    mov dl,0x00
    mov cx,0x0011
    call DRAW_VERTICAL_BORDER

    ; if edge is same color as border, skip
    mov al,[BORDER_EDGE_COLOR]
    cmp al,ah
    jz DRAW_GAME_BORDER_DONE

    call DRAW_GAME_BORDER_EDGE

  DRAW_GAME_BORDER_DONE:
    pop dx
    pop cx
    pop bx
    pop ax
    popf
    ret


DRAW_MENU_BORDER:
    pushf
    push ax
    push bx
    push cx
    push dx

    ; clear bottom row (row c0, column 0x00)
    mov ax,0x0000
    mov bx,0x0000
    mov dl,0xc0
    mov cx,0x0028
    call DRAW_HORIZONTAL_BORDER

    ; set color = light blue
    mov al,[BORDER_COLOR]
    mov ah,al

    ; draw lower border around demo map (row 0xb8, column 0x00)
    mov bx,0x0000
    mov dl,0xb8
    mov cx,0x0028
    caLL DRAW_HORIZONTAL_BORDER

    ; draw upper border around demp map (row 0x50, column 0x08)
    mov bx,0x0008
    mov dl,0x50
    mov cx,0x0026
    call DRAW_HORIZONTAL_BORDER

    ; draw left border of demo map (row 0x50, column 0x00)
    mov bx,0x0000
    mov dl,0x50
    mov cx,0x000e
    call DRAW_VERTICAL_BORDER

    ; draw right border of demo map (row 0x50, column 0x0138)
    mov bx,0x0138
    mov dl,0x50
    mov cx,0x000e
    call DRAW_VERTICAL_BORDER

    ; if edge is same color as border, skip
    mov al,[BORDER_EDGE_COLOR]
    cmp al,ah
    jz DRAW_MENU_BORDER_DONE

    call DRAW_MENU_BORDER_EDGE

  DRAW_MENU_BORDER_DONE:
    pop dx
    pop cx
    pop bx
    pop ax
    popf
    ret


DRAW_VERTICAL_BORDER:
    ; parameters:
    ;  ax = video data to write
    ;  bx = starting column
    ;  cx = number of rows to write
    ;  dl = starting row

    push bx
    push dx
    push di

    ; bx => starting offset
    call GET_VGA_OFFSET
    mov bx,di

    mov dx,0x0a00       ; move forward 8 rows
    call DRAW_BORDER

    pop di
    pop dx
    pop bx
    ret


DRAW_HORIZONTAL_BORDER:
    ; parameters:
    ;  ax = video data to write
    ;  bx = starting column
    ;  cx = number of rows to write
    ;  dl = starting row

    push bx
    push dx
    push di

    ; bx => starting offset
    call GET_VGA_OFFSET
    mov bx,di

    mov dx,0x0008       ; move forward 8 columns
    call DRAW_BORDER

    pop di
    pop dx
    pop bx
    ret


DRAW_BORDER:
    ; parameters:
    ;  ax = video data to write
    ;  bx = starting offset
    ;  cx = number of rows to write
    ;  dx = number of bytes to advance

    pushf
    push bx
    push cx

  DRAW_BORDER_LOOP:
    call WRITE_BORDER_BLOCK
    add bx,dx
    loop DRAW_BORDER_LOOP

    pop cx
    pop bx
    popf
    ret


DRAW_GAME_BORDER_EDGE:
    push ax
    push bx
    push cx
    push dx

    mov al,[BORDER_EDGE_COLOR]

    ; draw left edge of game map
    mov bx,0x0007
    mov dl,0x07
    mov cx,0x00b2
    call DRAW_VERTICAL_LINE
    ; draw right edge of game map
    mov bx,0x00b8
    mov dl,0x07
    mov cx,0x00b2
    call DRAW_VERTICAL_LINE
    ; draw top edge of game map
    mov bx,0x0007
    mov dl,0x07
    mov cx,0x00b2
    call DRAW_HORIZONTAL_LINE
    ; draw bottom edge of game map
    mov bx,0x0007
    mov dl,0xb8
    mov cx,0x00b2
    call DRAW_HORIZONTAL_LINE

    ; draw party frame first divider (row 0x20, column 0xc0)
    mov bx,0x00c0
    mov dl,0x20
    mov cx,0x0011
    ;call DRAW_HORIZONTAL_BORDER
    ; draw party frame second divider (row 0x40, column 0xc0)
    mov bx,0x00c0
    mov dl,0x40
    mov cx,0x0011
    ;call DRAW_HORIZONTAL_BORDER
    ; draw party frame third divider (row 0x60, column 0xc0)
    mov bx,0x00c0
    mov dl,0x60
    mov cx,0x0011
    ;call DRAW_HORIZONTAL_BORDER

    ; draw top edge of player 1
    mov bx,0x00bf
    mov dl,0x07
    mov cx,0x007a
    call DRAW_HORIZONTAL_LINE
    ; draw left edge of player 1
    mov bx,0x00bf
    mov dl,0x07
    mov cx,0x001a
    call DRAW_VERTICAL_LINE
    ; draw bottom edge of player 1
    mov bx,0x00bf
    mov dl,0x20
    mov cx,0x007a
    call DRAW_HORIZONTAL_LINE
    ; draw right edge of player 1
    mov bx,0x0138
    mov dl,0x07
    mov cx,0x001a
    call DRAW_VERTICAL_LINE

    ; draw top edge of player 2
    mov bx,0x00bf
    mov dl,0x27
    mov cx,0x007a
    call DRAW_HORIZONTAL_LINE
    ; draw left edge of player 2
    mov bx,0x00bf
    mov dl,0x27
    mov cx,0x001a
    call DRAW_VERTICAL_LINE
    ; draw bottom edge of player 2
    mov bx,0x00bf
    mov dl,0x40
    mov cx,0x007a
    call DRAW_HORIZONTAL_LINE
    ; draw right edge of player 2
    mov bx,0x0138
    mov dl,0x27
    mov cx,0x001a
    call DRAW_VERTICAL_LINE

    ; draw top edge of player 3
    mov bx,0x00bf
    mov dl,0x47
    mov cx,0x007a
    call DRAW_HORIZONTAL_LINE
    ; draw left edge of player 3
    mov bx,0x00bf
    mov dl,0x47
    mov cx,0x001a
    call DRAW_VERTICAL_LINE
    ; draw bottom edge of player 3
    mov bx,0x00bf
    mov dl,0x60
    mov cx,0x007a
    call DRAW_HORIZONTAL_LINE
    ; draw right edge of player 3
    mov bx,0x0138
    mov dl,0x47
    mov cx,0x001a
    call DRAW_VERTICAL_LINE

    ; draw top edge of player 4
    mov bx,0x00bf
    mov dl,0x67
    mov cx,0x007a
    call DRAW_HORIZONTAL_LINE
    ; draw left edge of player 4
    mov bx,0x00bf
    mov dl,0x67
    mov cx,0x001a
    call DRAW_VERTICAL_LINE
    ; draw bottom edge of player 4
    mov bx,0x00bf
    mov dl,0x80
    mov cx,0x007a
    call DRAW_HORIZONTAL_LINE
    ; draw right edge of player 4
    mov bx,0x0138
    mov dl,0x67
    mov cx,0x001a
    call DRAW_VERTICAL_LINE

    ; draw top edge of text window
    mov bx,0x00bf
    mov dl,0x87
    mov cx,0x0081
    call DRAW_HORIZONTAL_LINE
    ; draw right edge of text window
    mov bx,0x00bf
    mov dl,0x87
    mov cx,0x0039
    call DRAW_VERTICAL_LINE

    pop dx
    pop cx
    pop bx
    pop ax
    ret


DRAW_MENU_BORDER_EDGE:
    push ax
    push bx
    push cx
    push dx

    mov al,[BORDER_EDGE_COLOR]

    ; draw upper edge of bottom border
    mov bx,0x0007
    mov dl,0xb8
    mov cx,0x0132
    call DRAW_HORIZONTAL_LINE

    ; draw upper edge of top border
    mov bx,0x001b
    mov dl,0x50
    mov cx,0x010a
    call DRAW_HORIZONTAL_LINE

    ; draw lower edge of top border
    mov bx,0x0007
    mov dl,0x57
    mov cx,0x0132
    call DRAW_HORIZONTAL_LINE

    ; draw right edge of left border
    mov bx,0x0007
    mov dl,0x57
    mov cx,0x0062
    call DRAW_VERTICAL_LINE

    ; draw left edge of right border
    mov bx,0x0138
    mov dl,0x57
    mov cx,0x0062
    call DRAW_VERTICAL_LINE

    pop dx
    pop cx
    pop bx
    pop ax
    ret


DRAW_HORIZONTAL_LINE:
    ; parameters:
    ;  al = video data to write
    ;  bx = starting column
    ;  cx = number of pixels to write
    ;  dl = starting row

    push bx
    push cx
    push di
    push ds

    ; ds:bx => starting offset
    call GET_VGA_OFFSET
    mov bx,di
    mov ds,[VIDEO_SEGMENT]

  DRAW_HORIZONTAL_LINE_LOOP:
    mov [bx],al
    inc bx
    loop DRAW_HORIZONTAL_LINE_LOOP

    pop ds
    pop di
    pop cx
    pop bx
    ret


DRAW_VERTICAL_LINE:
    ; parameters:
    ;  al = video data to write
    ;  bx = starting column
    ;  cx = number of pixels to write
    ;  dl = starting row

    push bx
    push cx
    push di
    push ds

    ; ds:bx => starting offset
    call GET_VGA_OFFSET
    mov bx,di
    mov ds,[VIDEO_SEGMENT]

  DRAW_VERTICAL_LINE_LOOP:
    mov [bx],al
    add bx,0x0140
    loop DRAW_VERTICAL_LINE_LOOP

    pop ds
    pop di
    pop cx
    pop bx
    ret


; Outputs an 8x8 block used for building the border
WRITE_BORDER_BLOCK:
    ; parameters
    ;  ax = word to write
    ;  bx = byte offset into row

    push cx
    push di
    push ds

    ; get video data
    mov ds,[VIDEO_SEGMENT]

    ; clear di & set cx = 8 for outer loop
    mov di,0x0000
    mov cx,0x0008

  WRITE_BORDER_BLOCK_ROW_LOOP:
    push cx
    mov cl,0x04

  WRITE_BORDER_BLOCK_COL_LOOP:
    mov [bx+di],ax
    add di,0x0002
    loop WRITE_BORDER_BLOCK_COL_LOOP

    ; advance to next row
    pop cx
    add di,0x0138
    loop WRITE_BORDER_BLOCK_ROW_LOOP

    pop ds
    pop di
    pop cx
    mov ax,ax       ; set flags?
    ret


; ===== dungeon functions =====

DRAW_DUNGEON_WALL_LINE:
    ; parameters:
    ;  ah = current "block" number
    ;  cl = column
    ;  ch = top row
    ;  dl = bottom row

    pushf
    push ax
    push cx

    cmp ah,0x20
    ja DRAW_DUNGEON_DOOR_LINE

    ; draw brown wall
    mov al,0x06
    call DRAW_DUNGEON_LINE
    jmp DRAW_DUNGEON_WALL_LINE_DONE

  DRAW_DUNGEON_DOOR_LINE:
    ; draw grey door
    mov al,0x07
    call DRAW_DUNGEON_LINE
    inc cl
    call DRAW_DUNGEON_LINE

  DRAW_DUNGEON_WALL_LINE_DONE:
    pop cx
    pop ax
    popf
    ret


DRAW_DUNGEON_CHEST_LINE:
    ; parameters:
    ;  ah = current "block" number
    ;  cl = column
    ;  ch = top row
    ;  dl = bottom row

    pushf
    push ax

    ; draw yellow chest
    mov al,0x0e
    call DRAW_DUNGEON_LINE

    pop ax
    popf
    ret


DRAW_DUNGEON_LINE:
    ; parameters:
    ;  ah = current "block" number (20 for doorway at 00)
    ;  al = color to write
    ;  cl = column
    ;  ch = top row
    ;  dl = bottom row

    pushf
    push ax
    push bx
    push cx
    push dx
    push di
    push es

    ; get video segment
    mov es,[VIDEO_SEGMENT]

    ; offset column by 20 pixels
    add cl,0x20

    ; set dh = # of rows
    mov dh,dl
    sub dh,ch

    ; set dl = starting row (offset by 20 pixels)
    mov dl,ch
    add dl,0x0020

    ; set bx = starting column
    mov bl,cl
    mov bh,0x00

    ; es:di => location to write line
    call GET_VGA_OFFSET

    ; if ah == 0x20 (in doorway), handle it differently
    cmp ah,0x20
    jz DRAW_DUNGEON_LINE_DOOR

  DRAW_DUNGEON_LINE_WALL_LOOP:
    ; move pixel into video buffer
    or [es:di],al

    ; advance to next row
    add di,0x0140
    dec dh
    jnz DRAW_DUNGEON_LINE_WALL_LOOP

    jmp DRAW_DUNGEON_LINE_DONE

  DRAW_DUNGEON_LINE_DOOR:

    ; set pixel = black
    mov al,0x00

  DRAW_DUNGEON_LINE_DOOR_LOOP:
    ; and pixel into both pages
    and [es:di],al

    ; advance to next row
    add di,0x0140
    dec dh
    jnz DRAW_DUNGEON_LINE_DOOR_LOOP

  DRAW_DUNGEON_LINE_DONE:
    pop es
    pop di
    pop dx
    pop cx
    pop bx
    pop ax
    popf
    ret


DRAW_DUNGEON_LADDER_PIXEL:
DRAW_PIXEL:
    ; parameters:
    ;  ch = row number
    ;  cl = column number

    mov al,0x0f

    pushf
    push ax
    push bx
    push cx
    push dx
    push di
    push es

    ; get video segment
    mov es,[VIDEO_SEGMENT]

    ; offset row/column by 20 pixels
    add ch,0x20
    add cl,0x20

    ; set bx = column
    mov bl,cl
    mov bh,0x00

    ; set dl = row
    mov dl,ch

    ; es:di => location to write pixel
    call GET_VGA_OFFSET

    ; write pixel into video buffer
    stosb

    pop es
    pop di
    pop dx
    pop cx
    pop bx
    pop ax
    popf
    ret


PROCESS_GRAPHIC_DATA:
    ; expands
    ; params:
    ;  bx => data address
    ;  cx = data size

    pushf
    pusha
    push es

    ; allocate memory for unpacked graphic data
    mov ax,cx
    shl ax,1
    call ALLOCATE_MEMORY

    ; es:di -> target area for data
    mov es,ax
    mov di,0

    ; store ds now; we'll need it later
    push ds

    ; ds:si -> source area for data
    mov si,[bx]             ; offset
    mov ax,[bx+0x02]        ; segment
    mov ds,ax

  PROCESS_GRAPHIC_DATA_LOOP:
    ; unpack EGA's two-color byte to two one-color bytes in VGA
    lodsb
    call UNPACK_EGA_VIDEO_DATA
    stosw
    loop PROCESS_GRAPHIC_DATA_LOOP

    ; restore ds so we can save the new address
    pop ds

    ; free the packed data
    call FREE_GRAPHIC_FILE

    ; store new data address for unpacked data
    mov ax,es
    mov byte [bx],0         ; offset
    mov [bx+0x02],ax        ; segment

    pop es
    popa
    popf
    ret


; ===== shared gfx functions =====

; include the core VGA driver functions
include 'vgacore.asm'

; ===== shared gfx functions =====

include 'gfxcore.asm'

; ===== supporting libraries =====

include '../common/video/vga.asm'
include '../common/vidfile.asm'
include '../common/xchgs.asm'


; ===== far functions here (jumped to from above) =====
include 'vidfar.asm'
