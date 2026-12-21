; VGACORE.ASM
; Author: Michael C. Maggio
;
; Ultima 3 Upgrade common VGA routines. Shared by both the standard VGA and
; EGA drivers.


; ===== text window functions =====

SCROLL_TEXT_WINDOW:
    push ax
    push bx
    push cx
    push dx
    push bp

    ; scroll window up 1 line from line 11,18 to 17,27
    mov al,0x01
    mov bh,0x00
    mov ch,0x11
    mov cl,0x18
    mov dh,0x17
    mov dl,0x27
    mov ah,0x06
    int 0x10

    ; drawing the ">" character is in game code

    pop bp
    pop dx
    pop cx
    pop bx
    pop ax
    ret


; ===== clear functions =====

; Clears the entire game window (to black)
CLEAR_GAME_WINDOW:
    push ax
    push bx
    push cx
    push dx
    push bp

    ; clear window from [text] line 01,01 to 16,16
    mov bx,0x0000
    mov cx,0x0101
    mov dx,0x1616
    mov ax,0x0600
    int 0x10

    pop bp
    pop dx
    pop cx
    pop bx
    pop ax
    ret


CLEAR_DEMO_WINDOW:
    push ax
    push bx
    push cx
    push dx
    push bp

    ; clear window from lines 0b,01 to 16,26
    mov al,0x00
    mov ch,0x0b
    mov cl,0x01
    mov dh,0x16
    mov dl,0x26
    mov bh,0x00
    mov ah,0x06
    int 0x10

    pop bp
    pop dx
    pop cx
    pop bx
    pop ax
    ret


CLEAR_SCREEN:
    pushf
    push ax
    push cx
    push di
    push es

    ; clear ax & direction flag
    mov ax,0x0000
    cld

    ; set es:di to start of video segment
    mov es,[VIDEO_SEGMENT]
    mov di,0x0000

    ; write 320x200 bytes to video seg
    mov cx,0x7d00
    repz
    stosw

    ; setting the cursor position happens in game code

    pop es
    pop di
    pop cx
    pop ax
    popf
    ret


; ===== display character functions =====

; Displays a character in the text window
DISPLAY_CHAR:
    ; parameters:
    ;  al = ASCII character
    ;  cl = column position
    ;  ch = row position
    push bx

    mov bx,0x0000
    call DISPLAY_CHAR_WITH_OFFSET

    pop bx
    ret

; Displays a character in the text window with a relative pixel offset in bh,bl
DISPLAY_CHAR_WITH_OFFSET:
    ; parameters:
    ;  al = ASCII character
    ;  cl = column position
    ;  ch = row position
    ;  bl = column pixel offset (cl*8+bl)
    ;  bh = row pixel offset (ch*8+bh)
    push dx
    push si

    ; dx:si => charset file
    push bx
    lea bx,[CHARSET_ADDR]
    mov si,[bx]
    mov dx,[bx+0x02]
    pop bx

    call DISPLAY_CHAR_COMMON

    pop si
    pop dx
    ret


; Displays a character with a provided charset in dx:si
DISPLAY_CHAR_COMMON:
    ; parameters:
    ;  al = ASCII character
    ;  cl = column position
    ;  ch = row position
    ;  bl = column pixel offset (cl*8+bl)
    ;  bh = row pixel offset (ch*8+bh)
    ;  dx:si => charset file

    pushf
    push ax
    push bx
    push cx
    push dx
    push di
    push si
    push bp
    push ds
    push es
    cld

    ; get video segment
    mov es,[VIDEO_SEGMENT]

    ; check that charset is loaded
    and dx,dx
    jz DISPLAY_CHAR_NO_CHARSET

    ; ds:si => charset file
    mov ds,dx

    ; calculate offset into charset.ult
    mov ah,0x00
    mov dx,0x0040       ; 0x40 bytes per VGA character
    mul dx              ; offset from start of charset.ult to start of char
    add si,ax           ; SI = offset from start of segment to start of char

    ; calculate row offset into video buffer
    mov ah,0x00
    mov al,ch
    mov dx,0x0a00       ; 0xa00 bytes in 1 VGA 40-char row
    mul dx              ; # of bytes to start of row number
    add al,bh           ; add in row pixel offset (if any)
    adc ah,0x00
    mov bp,ax

    ; calculate col offset starting at row offset
    mov ah,0x00
    mov al,cl
    mov dl,0x08
    mul dl              ; 8 bytes across 1 VGA column
    add al,bl           ; add in column pixel offset (if any)
    adc ah,0x00

    ; offset into video buffer for start of text
    add bp,ax

    ; set vars for loop
    mov di,0x0000
    mov cx,0x0008

  DISPLAY_CHAR_ROW_LOOP:
    mov dx,0x0004

  DISPLAY_CHAR_COL_LOOP:
    ; transfer a word to the video buffer
    lodsw
    mov [es:bp+di],ax
    add di,0x0002
    dec dx
    jnz DISPLAY_CHAR_COL_LOOP

    add di,0x0138       ; move DI to beginning of next row
    loop DISPLAY_CHAR_ROW_LOOP

  DISPLAY_CHAR_DONE:
    pop es
    pop ds
    pop bp
    pop si
    pop di
    pop dx
    pop cx
    pop bx
    pop ax
    popf
    ret

  DISPLAY_CHAR_NO_CHARSET:
    ; set system cursor position
    mov ah,0x02
    mov bh,0x00
    mov dx,cx
    int 0x10

    ; display character using system charset
    mov ah,0x09
    mov bl,0x0f
    mov cx,0x0001
    int 0x10

    jmp DISPLAY_CHAR_DONE


; Translates a moon number to a moon character for display
DISPLAY_MOON_CHAR:
    ; parameters:
    ;  al = moon number (0-7)
    ;  cl = column position
    ;  ch = row position

    pushf
    push ax
    push bx
    push dx
    push si

    ; remove high bits
    and al,0x07

    ; dx:si => charset file
    lea bx,[MOONS_ADDR]
    mov si,[bx]
    mov dx,[bx+0x02]

    ; bx = pixel offset
    mov bx,0x0000

    call DISPLAY_CHAR_COMMON

    pop si
    pop dx
    pop bx
    pop ax
    popf
    ret


; ===== display tile functions =====

DISPLAY_TILE:
    ; parameters:
    ;  bx = starting pixel column of game map (x)
    ;  ch = # of tiles down (y coordinate)
    ;  cl = # of tiles across (x coordinate)
    ;  dh = tile number
    ;  dl = starting pixel row of game map (y)

    pushf
    pusha                   ; 80186 instruction
    push ds
    push es

    ; get video segment
    mov es,[VIDEO_SEGMENT]

    ; ds:si => shapes file
    push bx
    lea bx,[SHAPES_ADDR]
    mov si,[bx]
    mov ax,[bx+0x02]
    mov ds,ax
    pop bx

    ; calculate offset to start of tile
    push dx
    mov ax,0x0100           ; size of one VGA tile in bytes
    mov dl,dh
    mov dh,0x00
    mul dx
    pop dx

    ; calculate offset to tile within shapes file
    add si,ax

    ; get pixel row of tile
    shl ch,4                ; multiply tile row * 16 (80186 instruction)
    add dl,ch

    ; get pixel column of tile
    xor ch,ch
    shl cx,4                ; multiply tile column * 16
    add bx,cx

    ; set di = starting offset of game map in video buffer
    call GET_VGA_OFFSET

    ; make sure direction flag is clear
    cld

    ; prepare to write 0x10 (16) rows
    mov cx,0x0010

  DISPLAY_TILE_ROW:
    ; write 0x08 words within the row (16 columns)
    ; (rewritten without loop for performance)
    movsw
    movsw
    movsw
    movsw
    movsw
    movsw
    movsw
    movsw

    ; loop to next row
    add di,0x0130           ; distance to beginning of next row w/i tile
    loop DISPLAY_TILE_ROW

    pop es
    pop ds
    popa
    popf
    ret


; ===== tile animation functions =====

SCROLL_TILE:
    ; parameters:
    ;  bl = tile number

    pushf
    push ax
    push bx
    push cx
    push dx
    push bp
    push es

    ; handle moongates and exodus differently
    cmp bl,0x22
    jz SCROLL_TILE_MOONGATE
    cmp bl,0x1f
    jz SCROLL_TILE_EXODUS

  SCROLL_TILE_START:
    ; es:bx => tile in shapes file
    call GET_TILE_OFFSET
    mov bx,ax

    mov cx,0x0008

  SCROLL_TILE_ROW:
    mov ax,[es:bx]
    push cx
    push bx

    mov cl,0x0f
  SCROLL_TILE_COL:
    add bx,0x10
    xchg ax,[es:bx]
    loop SCROLL_TILE_COL

    pop bx
    pop cx
    mov [es:bx],ax
    add bx,0x0002
    loop SCROLL_TILE_ROW

  SCROLL_TILE_DONE:
    pop es
    pop bp
    pop dx
    pop cx
    pop bx
    pop ax
    popf
    ret

  SCROLL_TILE_MOONGATE:
    mov al,[MOONGATE_STYLE]     ; al = animation style
    lea bp,[MOONGATE_CTR]       ; bp -> tick counter
    mov cl,[MOONGATE_TICKS]     ; cl = max ticks
    jmp SCROLL_TILE_STYLE

  SCROLL_TILE_EXODUS:
    mov al,[EXODUS_STYLE]       ; al = animation style
    lea bp,[EXODUS_CTR]         ; bp -> tick counter
    mov cl,[EXODUS_TICKS]       ; cl = max ticks

  SCROLL_TILE_STYLE:
    ; style 0 = no animation
    cmp al,0x00
    jz SCROLL_TILE_DONE
    ; style 1 = scroll
    cmp al,0x01
    jz SCROLL_TILE_START

    ; style 2+ = sprite
    ; update based on animation tick
    inc byte [ds:bp]            ; increment tick counter
    cmp [ds:bp],cl              ; check if equal to max ticks
    jnz SCROLL_TILE_DONE        ; if not, don't animate yet

    ; reset tick counter
    mov byte [ds:bp],0x00

    ; animate sprite
    call UPDATE_SPRITE_TILE
    jmp SCROLL_TILE_DONE


SWAP_TILE_ROWS:
    ; parameters:
    ;  bl = tile number
    ;  ch = row 1
    ;  cl = row 2

    pushf
    push ax
    push bx
    push cx
    push si
    push di
    push ds
    push es

    ; es:ax = es:bx => tile in shapes file
    call GET_TILE_OFFSET
    mov bx,ax

    ; cl = row # * 16 bytes/row = byte offset for row
    shl cl,4

    ; set es:di => first row in shapes file +2
    add al,cl
    adc ah,0x00
    mov di,ax
    add di,0x04

    ; ch = row # * 16 bytes/row = byte offset for row
    shl ch,4

    ; set ds:si => second row in shapes file +2
    add bl,ch
    adc bh,0x00
    mov si,bx
    add si,0x04
    push es
    pop ds

    ; swap two words (8 bytes) of tile row
    mov cx,0x0004
    call REP_XCHGSW

    pop es
    pop ds
    pop di
    pop si
    pop cx
    pop bx
    pop ax
    popf
    ret


SWAP_TILES:
    ; parameters:
    ;  bl = tile number 1
    ;  bh = tile number 2

    pushf
    push ax
    push bx
    push cx
    push si
    push di
    push ds
    push es

    cld

    ; es:di => tile 1 in shapes file
    call GET_TILE_OFFSET
    mov di,ax

    ; set bl = tile number 2
    mov bl,bh

    ; ds:si => tile 2 in shapes file
    call GET_TILE_OFFSET
    mov si,ax
    push es
    pop ds

    ; swap 0x80 words
    mov cx,0x0080
    call REP_XCHGSW

    pop es
    pop ds
    pop di
    pop si
    pop cx
    pop bx
    pop ax
    popf
    ret


UPDATE_SPRITE_TILE:
    ; parameters:
    ;  bl = tile number

    pushf
    push ax
    push bx
    push cx
    push dx
    push si
    push di
    push bp
    push ds
    push es

    cmp bl,0x22
    jz UPDATE_SPRITE_TILE_MOONGATE

    cmp bl,0x1f
    jz UPDATE_SPRITE_TILE_EXODUS

    ; not supported, just exit
    jmp UPDATE_SPRITE_TILE_DONE

  UPDATE_SPRITE_TILE_MOONGATE:
    ; load moongate sprite data
    lea bp,[MOONGATE_ADDR]          ; bp -> address of sprite sheet
    lea di,[MOONGATE_IDX]           ; di -> current index into sprite sheet
    mov cl,[MOONGATE_STYLE]         ; cl = max number of sprites
    jmp UPDATE_SPRITE_TILE_INC

  UPDATE_SPRITE_TILE_EXODUS:
    ; load exodus sprite data
    lea bp,[EXODUS_ADDR]            ; bp -> address of sprite sheet
    lea di,[EXODUS_IDX]             ; di -> current index into sprite sheet
    mov cl,[EXODUS_STYLE]           ; cl = max number of sprites

  UPDATE_SPRITE_TILE_INC:
    ; if style is < 2, return
    cmp cl,0x02
    jb UPDATE_SPRITE_TILE_DONE

    ; get and increment sprite index
    mov bh,[di]                     ; bh = current index into sprite sheet
    inc bh

    ; reset index back to 0 if it exceeds max
    cmp bh,cl
    jb UPDATE_SPRITE_TILE_START
    mov bh,0x00

  UPDATE_SPRITE_TILE_START:
    mov [di],bh                     ; update sprite index

    ; es:di => tile to update in shapes file
    call GET_TILE_OFFSET
    mov di,ax

    ; set bl = current sprite tile index
    mov bl,bh

    ; ds:si => current tile in sprite file
    call GET_TILE_OFFSET
    mov si,ax
    mov ax,[ds:bp+02]
    mov ds,ax

    ; move 0x80 words
    cld
    mov cx,0x0080
    rep movsw

  UPDATE_SPRITE_TILE_DONE:
    pop es
    pop ds
    pop bp
    pop di
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    popf
    ret


GET_TILE_OFFSET:
    ; parameters:
    ;  bl = tile number
    ; returns:
    ;  es:ax => tile in shapes file

    pushf
    push bx
    push dx
    push bp

    ; set ax = tile offset
    xor bh,bh
    mov ax,0x0100           ; size of VGA tile
    mul bx
    mov bx,ax

    ; es:dx => shapes file
    lea bp,[SHAPES_ADDR]
    mov dx,[ds:bp]
    mov ax,[ds:bp+0x02]
    mov es,ax

    ; es:ax => tile in shapes file
    mov ax,bx
    add ax,dx

    pop bp
    pop dx
    pop bx
    popf
    ret


; ===== screen inversion functions =====

INVERT_PARTY_MEMBER_BOX:
    pushf
    push ax
    push bx
    push cx
    push dx
    push ds

    ; get video segment
    mov ds,[VIDEO_SEGMENT]

    ; set dl = number of rows to loop through
    mov dl,0x18

    ; compute row offset
    mov ah,0x00
    mov bl,0x28
    mul bl
    add al,0x0a
    mov bh,al

    ; compute column offset
    mov bl,0xc0

    ; loop for each row
  INVERT_PARTY_MEMBER_BOX_ROW_LOOP:

    ; loop for each column
    mov cx,0x003c
  INVERT_PARTY_MEMBER_BOX_COL_LOOP:

    ; invert word in row
    xor word [bx],0x0f0f

    ; advance to next word
    inc bx
    inc bx
    loop INVERT_PARTY_MEMBER_BOX_COL_LOOP

    ; advance to next row
    add bx,0x00c8
    dec dl
    jnz INVERT_PARTY_MEMBER_BOX_ROW_LOOP

    pop ds
    pop dx
    pop cx
    pop bx
    pop ax
    popf
    ret


INVERT_GAME_SCREEN:
    push ax

    ; invert by white
    mov ax,0x0f0f
    call INVERT_GAME_SCREEN_WITH_MASK

    pop ax
    ret


INVERT_ENDGAME_SCREEN:
    ; parameters:
    ;  al = step number

    pushf
    push ax
    push bx

    ; step number must be 0-6, so get mod 7
    xor ah,ah
    mov bl,0x07
    div bl

    ; get offset into endgame inversion mask
    lea bx,[ENDGAME_MASK]
    add bl,ah
    adc bh,0x00

    ; invert by specified mask
    mov ax,[bx]
    call INVERT_GAME_SCREEN_WITH_MASK

    pop bx
    pop ax
    popf
    ret


INVERT_GAME_SCREEN_WITH_MASK:
    ; parameters:
    ;  ax = inversion mask

    pushf
    push bx
    push cx
    push dx
    push ds

    ; get video segment
    mov ds,[VIDEO_SEGMENT]

    ; set bx = start of game map
    mov bx,0x0a08

    ; loop for each row
    mov dx,0x00b0
  INVERT_GAME_SCREEN_ROW_LOOP:

    ; loop for each word in a row
    mov cx,0x0058
  INVERT_GAME_SCREEN_COL_LOOP:

    ; invert word in row
    xor word [bx],ax

    ; advance to next word
    inc bx
    inc bx
    loop INVERT_GAME_SCREEN_COL_LOOP

    ; advance to next row
    add bx,0x0090
    dec dx
    jnz INVERT_GAME_SCREEN_ROW_LOOP

    pop ds
    pop dx
    pop cx
    pop bx
    popf
    ret


INVERT_PARTY_MEMBER_NUMBER:
    ; parameters:
    ;  al = party member number

    pushf
    push ax
    push bx
    push cx
    push ds

    ; get video segment
    mov ds,[VIDEO_SEGMENT]

    mov ah,0x00
    dec al
    mov bl,0x28
    mul bl
    mov bh,al
    mov bl,0xf8

    ; loop for each row
    mov cx,0x0008
  INVERT_NUMBER_ROW_LOOP:
    push cx

    ; loop for each word in row
    mov cl,0x04
  INVERT_NUMBER_WORD_LOOP:
    xor word [bx],0x0f0f
    inc bx
    inc bx
    loop INVERT_NUMBER_WORD_LOOP

    pop cx
    add bx,0x0138       ; advance to next row
    loop INVERT_NUMBER_ROW_LOOP

    pop ds
    pop cx
    pop bx
    pop ax
    popf
    ret


; ===== intro functions =====

DISPLAY_BLANK_INTRO:

    pushf
    push ax
    push bx
    push cx
    push si
    push di
    push ds
    push es

    cld

    ; es:di => video buffer
    mov es,[VIDEO_SEGMENT]
    xor di,di

    ; ds:si => blank file
    lea bx,[BLANK_ADDR]
    mov si,[bx]
    mov ax,[bx+0x02]
    mov ds,ax

    ; prepare to copy 0x7d00 words from blank.vga to video buffer
    mov cx,0x7d00

  DISPLAY_BLANK_INTRO_LOOP:
    ; transfer word to video buffer
    movsw
    loop DISPLAY_BLANK_INTRO_LOOP

    pop es
    pop ds
    pop di
    pop si
    pop cx
    pop bx
    pop ax
    popf
    ret


; Copies an 8-pixel line of the EXOD.VGA file to the video buffer.  The starting
; column must begin at a byte offset (or it will be rounded down to one).
DISPLAY_EXOD_LINE:
    ; parameters:
    ;  ax = 0000 to write blanks, non-zero otherwise
    ;  bx = starting column
    ;  dl = starting row on source
    ;  dh = starting row on destination

    pusha
    push ds
    push es

    ; inline SET_SEGMENT for performance
    push cs
    pop ds

    cld

    ; prepare to write 4 words (8 pixels)
    mov cx,0x0004

    ; si = offset of pixel within EXOD.VGA
    call GET_VGA_OFFSET
    mov si,di

    ; es:di => starting pixel on video buffer
    xchg dl,dh
    mov es,[VIDEO_SEGMENT]
    call GET_VGA_OFFSET

    ; check if we are writing zero
    and ax,ax
    jz DISPLAY_EXOD_LINE_BLANK

    ; ds:si => starting pixel in EXOD.VGA
    lea bx,[EXOD_ADDR]
    add si,[bx]
    mov ax,[bx+0x02]
    mov ds,ax

  DISPLAY_EXOD_LOOP:
    ; transfer data to video buffer
    rep movsw

  DISPLAY_EXOD_LINE_DONE:
    pop es
    pop ds
    popa
    retf

  DISPLAY_EXOD_LINE_BLANK:
    ; transfer blanks to video buffer
    rep stosw
    jmp DISPLAY_EXOD_LINE_DONE


DISPLAY_LORDBRIT_PIXEL:
    ; parameters:
    ;  cl = column number from pixel 0x14 (in pixels)
    ;  ch = row number (in pixels)

    pushf
    push ax
    push bx
    push dx

    ; set al = lt cyan
    mov al,[LORDBRIT_COLOR]

    ; set dl = row number
    mov dl,ch

    ; set bx = actual column number
    mov bl,cl
    xor bh,bh
    add bx,0x0014

    ; output pixel
    call WRITE_PIXEL

    pop dx
    pop bx
    pop ax
    popf
    ret


WRITE_PIXEL:
    ; parameters:
    ;  al = pixel to write
    ;  bx = pixel column number
    ;  dl = pixel row number

    pushf
    push ax
    push di
    push es

    ; get video segment
    mov es,[VIDEO_SEGMENT]

    ; make sure it's a 4-bit color
    and al,0x0f

    ; get cga offset
    call GET_VGA_OFFSET

    ; now write actual pixel
    mov [es:di],al

    pop es
    pop di
    pop ax
    popf
    ret


DISPLAY_ANIMATION_FRAME:
    ; parameters:
    ;  al = sequence number (0-3)
    ;  bl = column offset from pixel 0x14, counts once every 2 pixels
    ;       l.o. bit determines frame 0 or 1 in sequence

    pushf
    push ax
    push bx
    push cx
    push dx
    push si
    push di
    push ds
    push es

    cld

    ; get video segment
    mov es,[VIDEO_SEGMENT]

    ; set bx = starting column number
    shl bx,1
    add bx,0x0014

    ; set dl = starting row number
    mov dl,0xa8

    ; es:di => animation location in video buffer
    call GET_VGA_OFFSET

    ; si = offset to desired sequence in ANIMATE.VGA
    mov cx,0x1700           ; # of bytes per sequence
    mul cx
    mov si,ax

    ; determine frame 0 or 1 in sequence
    mov dx,bx
    and dx,0x0003           ; dx = 0 for frame 0, 2 for frame 1

    ; si = offset to desired frame in ANIMATE.VGA
    mov ax,0x05c0           ; 1/2 size of frame (since dx is double)
    mul dx
    add si,ax

    ; ds:si => starting pixel in ANIMATE.VGA
    lea bx,[ANIMATE_ADDR]
    add si,[bx]
    mov ax,[bx+0x02]
    mov ds,ax

    ; row loop counter
    mov cx,0x0010
  DISPLAY_ANIMATION_FRAME_ROW_LOOP:

    ; clear word before frame row
    mov word [es:di-0x02],0x0000

    ; column loop counter (counts every two pixels)
    mov dl,0x002e
  DISPLAY_ANIMATION_FRAME_COL_LOOP:
    ; transfer the word from input to output
    movsw

    ; advance to next column
    dec dl
    jnz DISPLAY_ANIMATION_FRAME_COL_LOOP

    ; clear word after frame row
    mov word [es:di],0x0000

    ; advance to next row
    add di,0x00e4           ; distance to next frame row (0x0140-2*0x2e)
    loop DISPLAY_ANIMATION_FRAME_ROW_LOOP

    pop es
    pop ds
    pop di
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    popf
    ret
