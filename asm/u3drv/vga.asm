; VGA.ASM
; Author: Michael C. Maggio
;
; Ultima 3 Upgrade VGA driver.  Outputs VGA data to video buffer at segment
; address A000.

; ===== start jumps into code here =====
include 'vidjmp.asm'


; ===== data here =====

CHARSET_FILE    db      "UPGRADE\CHARSET.VGA",0
SHAPES_FILE     db      "UPGRADE\SHAPES.VGA",0
MOONS_FILE      db      "UPGRADE\MOONS.VGA",0
BLANK_FILE      db      "UPGRADE\BLANK.VGA",0
EXOD_FILE       db      "UPGRADE\EXOD.VGA",0
ANIMATE_FILE    db      "UPGRADE\ANIMATE.VGA",0
PALETTE_FILE    db      "UPGRADE\U3VGA.PAL",0
THEME_PREFIX	db		"UPGRADE\VGATHEME.",0
GFX_DATA_FILE   db      "UPGRADE\GFX.DAT",0
MOONGATE_FILE   db      "UPGRADE\MOONGATE.VGA",0
EXODUS_FILE     db      "UPGRADE\EXODUS.VGA",0
MOONGATE_IDX    db      0       ; sprite index
MOONGATE_CTR    db      0       ; animation tick counter
EXODUS_IDX      db      0       ; sprite index
EXODUS_CTR      db      0       ; animation tick counter
VIDEO_SEGMENT   dw      0xa000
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
MOONGATE_STYLE          db      0x05    ; 0 = no animation, 1 = scroll; 2+ = # of sprites
MOONGATE_TICKS          db      0x02    ; if sprite, how many ticks between animation frames
EXODUS_STYLE            db      0x04    ; 0/1 = no animation; 2+ = # of sprites
EXODUS_TICKS            db      0x02    ; if sprite, how many ticks between animation frames
ENDGAME_MASK            dw      0x0e0e,0x0c0c,0x0909,0x0e0e,0x0909,0x0505,0x0606
BORDER_COLOR            db      0x00    ; unused in vga
BORDER_EDGE_COLOR       db      0       ; unused in vga
LORDBRIT_COLOR          db      0x0b    ; 0x0b = light cyan


; ===== video driver functions here =====

INIT_DRIVER:
    pushf
    push ax
    push dx

    ; don't reinitialize driver
    cmp [DRIVER_INIT],0x01
    jz INIT_DRIVER_DONE

    ; set vga video mode
    mov ah,0x00
    mov al,0x13
    int 0x10

    ; initialization of cursor is in game code

    ; load VGA palette from file
    lea dx,[PALETTE_FILE]
    call LOAD_VGA_PALETTE

    mov [DRIVER_INIT],0x01

  INIT_DRIVER_DONE:
    pop dx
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


; no buffer in VGA mode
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
    mov ah,0x01
    jmp DRAW_GEM_DONE

  DRAW_GEM_GRASS:
    cmp al,0x04
    jnz DRAW_GEM_BRUSH

    ; found grass tile (dark green)
    mov ah,0x22
    jmp DRAW_GEM_DONE

  DRAW_GEM_BRUSH:
    cmp al,0x08
    jnz DRAW_GEM_FOREST

    ; found brush tile (medium green)
    mov ah,0x42
    jmp DRAW_GEM_DONE

  DRAW_GEM_FOREST:
    cmp al,0x0c
    jnz DRAW_GEM_MOUNTAINS

    ; found forest tile (brigter green)
    mov ah,0x62
    jmp DRAW_GEM_DONE

  DRAW_GEM_MOUNTAINS:
    cmp al,0x10
    jnz DRAW_GEM_BRICK

    ; found mountains tile (brown)
    mov ah,0x16
    jmp DRAW_GEM_DONE

  DRAW_GEM_BRICK:
    cmp al,0x20
    jnz DRAW_GEM_FORCE

    ; found brick tile (dark red)
    mov ah,0x44
    jmp DRAW_GEM_DONE

  DRAW_GEM_FORCE:
    cmp al,0x80
    jnz DRAW_GEM_LAVA

    ; found force field tile (yellow)
    mov ah,0x68
    jmp DRAW_GEM_DONE

  DRAW_GEM_LAVA:
    cmp al,0x84
    jnz DRAW_GEM_WALL

    ; found lava tile (bright red)
    mov ah,0x74
    jmp DRAW_GEM_DONE

  DRAW_GEM_WALL:
    cmp al,0x8c
    jnz DRAW_GEM_DONE

    ; found wall tile (white)
    mov ah,0x0f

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

    ; duplicate left-right pixels of row
    mov al,ah

    ; toggle top row into video buffer
    xor [es:bx],ax

    ; toggle bottom row into video buffer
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

    ; load charset file if it's not already
    ;call LOAD_CHARSET_FILE

    ; clear the screen
    call CLEAR_SCREEN

    ; set ax to nonzero to output the border
    mov ax,0x0001

    ; draw left border of game map (row 0x00, column 0x00)
    mov bx,0x0000
    mov dl,0x00
    mov cx,0x0018
    call DRAW_VERTICAL_BORDER

    ; draw top border of game map (row 0x00, column 0x00)
    mov bx,0x0000
    mov dl,0x00
    mov cx,0x0018
    call DRAW_HORIZONTAL_BORDER

    ; draw right border of game map (row 0x00, column 0xb8)
    mov bx,0x00b8
    mov dl,0x00
    mov cx,0x0018
    call DRAW_VERTICAL_BORDER

    ; draw bottom border of game map (row 0xb8, column 0x00)
    mov bx,0x0000
    mov dl,0x0b8
    mov cx,0x0018
    call DRAW_HORIZONTAL_BORDER

    ; draw party frame right border (row 0, column 0x138)
    mov bx,0x0138
    mov dl,0x00
    mov cx,0x0011
    call DRAW_VERTICAL_BORDER

    ; draw party frame top border (row 0x00, column 0xb8)
    mov bx,0x00b8
    mov dl,0x00
    mov cx,0x0011
    call DRAW_HORIZONTAL_BORDER

    ; draw party frame first divider (row 0x20, column 0xb8)
    mov bx,0x00b8
    mov dl,0x20
    mov cx,0x0011
    call DRAW_HORIZONTAL_BORDER

    ; draw party frame second divider (row 0x40, column 0xb8)
    mov bx,0x00b8
    mov dl,0x40
    mov cx,0x0011
    call DRAW_HORIZONTAL_BORDER

    ; draw party frame third divider (row 0x60, column 0xb8)
    mov bx,0x00b8
    mov dl,0x60
    mov cx,0x0011
    call DRAW_HORIZONTAL_BORDER

    ; draw party frame bottom border (row 0x80, column 0xb8)
    mov bx,0x00b8
    mov dl,0x80
    mov cx,0x0011
    call DRAW_HORIZONTAL_BORDER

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

    ; load charset file if it's not already
    ;call LOAD_CHARSET_FILE

    ; clear bottom row (row c0, column 0x00)
    mov ax,0x0000       ; set ax to 0 to output black
    mov bx,0x0000
    mov dl,0xc0
    mov cx,0x0028
    call DRAW_HORIZONTAL_BORDER

    inc ax              ; set ax to nonzero to output the border

    ; draw lower border around demo map (row 0xb8, column 0x00)
    mov bx,0x0000
    mov dl,0xb8
    mov cx,0x0028
    call DRAW_HORIZONTAL_BORDER

    ; draw upper border around demo map (row 0x50, column 0x00)
    mov bx,0x0000
    mov dl,0x50
    mov cx,0x0028
    call DRAW_HORIZONTAL_BORDER

    ; draw two bar junctions on top border
    mov al,0x0f
    mov cl,0x02
    mov ch,0x0a
    mov bl,0x04
    mov bh,0x00
    call DISPLAY_CHAR_WITH_OFFSET
    mov al,0x0f
    mov cl,0x24
    mov ch,0x0a
    mov bl,0x04
    mov bh,0x00
    call DISPLAY_CHAR_WITH_OFFSET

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

    pop dx
    pop cx
    pop bx
    pop ax
    popf
    ret


DRAW_VERTICAL_BORDER:
    ; parameters:
    ;  al = 0 for blank; non-0 for border
    ;  bx = starting column
    ;  cx = number of rows to write
    ;  dl = starting row

    pushf
    push ax
    push bx
    push cx
    push dx

    ; bx = starting column (in 8x8 char icons)
    shr bx,1
    shr bx,1
    shr bx,1
    ; dl = starting row (in 8x8 char icons)
    shr dl,1
    shr dl,1
    shr dl,1

    ; don't update char icon if blanking out border
    cmp al,0x00
    jz DRAW_VERTICAL_BORDER_LOOP

    ; al = char icon for bar junction
    mov al,0x0f

  DRAW_VERTICAL_BORDER_LOOP:  
    push cx
    mov cl,bl       ; cl = column
    mov ch,dl       ; ch = row
    call DISPLAY_CHAR
    pop cx

    ; don't update char icon if blanking out border
    cmp al,0x00
    jz DRAW_VERTICAL_BAR_CONTINUE

    ; update char icon for next iteration
    cmp cx,0x02
    jz DRAW_VERTICAL_BAR_LAST_ICON

    ; al = char icon for vertical bar
    mov al,0x0e
    jmp DRAW_VERTICAL_BAR_CONTINUE

  DRAW_VERTICAL_BAR_LAST_ICON:
    ; al = char icon for bar junction
    mov al,0x0f

  DRAW_VERTICAL_BAR_CONTINUE:
    ; advance to next row
    inc dl
    loop DRAW_VERTICAL_BORDER_LOOP

    pop dx
    pop cx
    pop bx
    pop ax
    popf
    ret


DRAW_HORIZONTAL_BORDER:
    ; parameters:
    ;  al = 0 for blank; non-0 for border
    ;  bx = starting column
    ;  cx = number of columns to write
    ;  dl = starting row

    pushf
    push ax
    push bx
    push cx
    push dx

    ; bx = starting column (in 8x8 char icons)
    shr bx,1
    shr bx,1
    shr bx,1
    ; dl = starting row (in 8x8 char icons)
    shr dl,1
    shr dl,1
    shr dl,1

    ; don't update char icon if blanking out border
    cmp al,0x00
    jz DRAW_HORIZONTAL_BORDER_LOOP

    ; al = char icon for bar junction
    mov al,0x0f

  DRAW_HORIZONTAL_BORDER_LOOP:  
    push cx
    mov cl,bl       ; cl = column
    mov ch,dl       ; ch = row
    call DISPLAY_CHAR
    pop cx

    ; don't update char icon if blanking out border
    cmp al,0x00
    jz DRAW_HORIZONTAL_BAR_CONTINUE

    ; update char icon for next iteration
    cmp cx,0x02
    jz DRAW_HORIZONTAL_BAR_LAST_ICON

    ; al = char icon for horizontal bar
    mov al,0x0d
    jmp DRAW_HORIZONTAL_BAR_CONTINUE

  DRAW_HORIZONTAL_BAR_LAST_ICON:
    ; al = char icon for bar junction
    mov al,0x0f

  DRAW_HORIZONTAL_BAR_CONTINUE:
    ; advance to next column
    inc bl
    loop DRAW_HORIZONTAL_BORDER_LOOP

    pop dx
    pop cx
    pop bx
    pop ax
    popf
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
    call DRAW_VERTICAL_LINE
    jmp DRAW_DUNGEON_WALL_LINE_DONE

  DRAW_DUNGEON_DOOR_LINE:
    ; draw grey door
    mov al,0x07
    call DRAW_VERTICAL_LINE
    inc cl
    call DRAW_VERTICAL_LINE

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
    call DRAW_VERTICAL_LINE

    pop ax
    popf
    ret


DRAW_VERTICAL_LINE:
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
    add dl,0x20

    ; set bx = starting column
    mov bl,cl
    mov bh,0x00

    ; es:di => location to write line
    call GET_VGA_OFFSET

    ; if ah == 20 (in doorway), handle it differently
    cmp ah,0x20
    jz DRAW_VERTICAL_LINE_DOOR

  DRAW_VERTICAL_LINE_WALL_LOOP:
    ; move pixel into video buffer
    or [es:di],al

    ; advance to next row
    add di,0x0140
    dec dh
    jnz DRAW_VERTICAL_LINE_WALL_LOOP

    jmp DRAW_VERTICAL_LINE_DONE

  DRAW_VERTICAL_LINE_DOOR:

    ; set pixel = black
    mov al,0x00

  DRAW_VERTICAL_LINE_DOOR_LOOP:
    ; and pixel into both pages
    and [es:di],al

    ; advance to next row
    add di,0x0140
    dec dh
    jnz DRAW_VERTICAL_LINE_DOOR_LOOP

  DRAW_VERTICAL_LINE_DONE:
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

    ; offset row/column by 0x20 pixels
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
    ret


; ===== shared gfx functions =====

; include the core VGA driver functions
include 'vgacore.asm'

; ===== shared gfx functions =====

include 'gfxcore.asm'

; ===== supporting libraries =====

include '../common/video/vga.asm'
include '../common/video/palette.asm'
include '../common/vidfile.asm'
include '../common/xchgs.asm'


; ===== far functions here (jumped to from above) =====
include 'vidfar.asm'
