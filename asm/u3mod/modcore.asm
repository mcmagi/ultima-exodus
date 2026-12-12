; MODCORE.ASM
; Author: Michael C. Maggio
;
; Common mod plugin functions that manage behavior and return data from the mod
; to the main program.  This includes functions to manage the following:
;  * world map
;    * load on startup (modify EXODUS.BIN:main - 0x2513)
;    * save on: Q&S, auto-save (modify EXODUS.BIN:save_sosaria_file - 0x207d)
;  * towns/castles/dungeons:
;    * enter
;  * ambrosia
;    * provide map name (modify EXODUS.BIN:enter_whirlpool - 0x2168)
;  * dawn
;    * appearance location (hard coded as 0x0e65 in display_moon_phases())
;  * starting location
;  * moongates:
;    * appearance
;    * entry to source & relocation to destination
;  * save file names (party/roster)
;  * yell: "evocare" locations
;  * search: exotics locations

TEMP_FILENAME       db  0x30 dup 0

INIT_MOD:
    ; returns:
    ;  signed flag = set if error, unset if successful
    push ax
    push bx
    push dx
    push es

    ; start by creating save dir
    call CREATE_SAVE_DIR

    ; set ds:dx = es:dx -> temp space for save filenames
    push ds
    pop es
    lea dx,[TEMP_FILENAME]

    call GET_WORLD_STR      ; es:dx -> world map save filename
    call TEST_FILE_EXISTS
    js INIT_MOD_DONE        ; return on error

    ; if file exists, proceed to party
    jnc INIT_MOD_PARTY

    ; otherwise, create the world map
    call RESET_WORLD_MAP

  INIT_MOD_PARTY:
    call GET_PARTY_STR      ; es:dx -> party save filename
    call TEST_FILE_EXISTS
    js INIT_MOD_DONE        ; return on error

    ; if file exists, proceed to roster
    jnc INIT_MOD_ROSTER

    ; otherwise, create the party
    call RESET_PARTY

  INIT_MOD_ROSTER:
    call GET_ROSTER_STR     ; es:dx -> roster save filename
    call TEST_FILE_EXISTS
    js INIT_MOD_DONE        ; return on error

    ; if file exists, proceed to done
    jnc INIT_MOD_DONE

    ; otherwise, create the roster
    call RESET_ROSTER

  INIT_MOD_DONE:
    pop es
    pop dx
    pop bx
    pop ax
    ret


TEST_FILE_EXISTS:
    ; param:
    ;  ds:dx -> filename
    ; returns:
    ;  carry = set if file does not exist, clear if exists

    push ax
    push bx

    ; try to open map file
    mov al,0x00     ; read
    mov ah,0x3d     ; fcn 0x3d = open file
    int 0x21

    ; if cannot open file, confirm why
    jc TEST_FILE_EXISTS_CHECK_CODE

    ; file exists, now close it and resume
    mov bx,ax
    mov ah,0x3e     ; fcn 0x3e = close file
    int 0x21
    jmp TEST_FILE_EXISTS_DONE

    ; set return flags
    test al,0x00    ; sf = false (success)
    clc             ; cf = false (exists)
    jmp TEST_FILE_EXISTS_DONE

  TEST_FILE_EXISTS_CHECK_CODE:
    ; if cannot open file
    cmp ax,0x0002   ; error code = file not found
    jnz TEST_FILE_EXISTS_ERROR

    ; set return flags
    test al,0x00    ; sf = false (success)
    stc             ; cf = true (does not exist)

  TEST_FILE_EXISTS_DONE:
    pop bx
    pop ax
    ret

  TEST_FILE_EXISTS_ERROR:
    or al,0xff      ; sf = true (error)
    jmp TEST_FILE_EXISTS_DONE


CREATE_SAVE_DIR:
    pushf
    push ax
    push dx

    ; if returns 00, skip save dir
    call GET_USE_SAVE_DIR
    cmp al,00
    jz CREATE_SAVE_DIR_RETURN

    lea dx,[SAVE_DIR]
    mov ah,0x39         ; 39 = create subdir
    int 0x21

  CREATE_SAVE_DIR_RETURN:
    pop dx
    pop ax
    popf
    ret


CLOSE_MOD:
    ret


GET_USE_SAVE_DIR:
    ; returns:
    ;  al = 01 for save dir enabled; 00 for disabled
    pushf

    ; if default mod
    mov al,[MOD_DEFAULT]
    cmp al,01
    jnz GET_USE_SAVE_DIR_TRUE       ; not default -> return true

    ; and save folder disabled
    mov ah,0x09                     ; fcn 09 = get save folder flag
    int 0x65
    cmp al,00
    jnz GET_USE_SAVE_DIR_TRUE       ; not disabled -> return true

    ; default & disabled -> set ax = 0 (false)
    mov ax,0x00
    jmp GET_USE_SAVE_DIR_DONE

  GET_USE_SAVE_DIR_TRUE:
    ; set ax = 1 (true)
    mov ax,0x01

  GET_USE_SAVE_DIR_DONE:
    popf
    ret


GET_POI_INDEX:
    ; parameters:
    ;  al,ah = x,y coordinates
    ; returns:
    ;  bx = poi index
    pushf
    push cx
    push di
    push es

    push ds
    pop es

    ; scan coordinate table until we find a match
    cld
    mov cx,[NUM_POI]
    mov bx,cx
    lea di,[XY_POI_TABLE]
    repnz
    scasw

    jnz GET_POI_INDEX_ERROR

    ; set bx = poi index
    sub bx,cx
    dec bx

  GET_POI_INDEX_RETURN:
    pop es
    pop di
    pop cx
    popf
    ret

  GET_POI_INDEX_ERROR:
    ; set bx = -1 if not found
    mov bx,0xffff
    jmp GET_POI_INDEX_RETURN


GET_POI_STR:
    ; parameters:
    ;  bx = poi index
    ;  es:dx = destination addr of poi map filename
    ; returns:
    ;  es:dx -> poi map filename
    pushf
    push bx
    push si
    push di

    ; copy string from ds:si -> es:di
    shl bx,1
    mov si,[bx+MAP_POI_TABLE]   ; ds:si -> poi map filename
    mov di,dx                   ; es:di -> destination
    call STRCPY

    pop di
    pop si
    pop bx
    popf
    ret


COPY_SAVE_DIR:
    ; parameters:
    ;  es:di -> destination space for save filename

    push si

    ; copy save dir from ds:si -> es:di
    lea si,[SAVE_DIR]
    call STRCPY

    pop si
    ret


COPY_SAVE_FILENAME:
    ; parameters:
    ;  ds:si -> source map filname
    ;  es:di -> destination space for save filename

    pushf
    push ax
    push cx
    push di

    ; if returns 00, skip save dir
    call GET_USE_SAVE_DIR
    cmp al,00
    jz COPY_SAVE_FILENAME_SKIP_DIR

    ; copy save dir into es:di
    call COPY_SAVE_DIR

    ; advance di to end of save dirname
    call STRLEN
    add di,cx

    ; append '\' to dirname
    mov byte [es:di],0x5c
    inc di

  COPY_SAVE_FILENAME_SKIP_DIR:
    ; copy string from ds:si -> es:di
    call STRCPY

    pop di
    pop cx
    pop ax
    popf
    ret


GET_WORLD_STR:
    ; parameters:
    ;  es:dx = destination addr of world map filename
    ;          (we do this to pass filenames to the game code)
    ; returns:
    ;  es:dx -> world map filename
    push si
    push di

    ; copy string from ds:si -> es:di
    lea si,[MAP_WORLD]          ; ds:si -> world map filename
    mov di,dx                   ; es:dx -> destination
    call COPY_SAVE_FILENAME

    pop di
    pop si
    ret


GET_WHIRLPOOL_STR:
    ; parameters:
    ;  es:dx = destination addr of whirlpool map filename
    ; returns:
    ;  es:dx -> whirlpool map filename
    push si
    push di

    ; copy string from ds:si -> es:di
    lea si,[MAP_WHIRLPOOL]      ; ds:si -> whirlpool map filename
    mov di,dx                   ; es:dx -> destination
    call STRCPY

    pop di
    pop si
    ret


GET_PARTY_STR:
    ; parameters:
    ;  es:dx = destination addr of party filename
    ; returns:
    ;  es:dx -> party filename
    push si
    push di

    ; copy string from ds:si -> es:di
    lea si,[SAVE_PARTY]         ; ds:si -> party filename
    mov di,dx                   ; es:dx -> destination
    call COPY_SAVE_FILENAME

    pop di
    pop si
    ret


GET_ROSTER_STR:
    ; parameters:
    ;  es:dx = destination addr of roster filename
    ; returns:
    ;  es:dx -> roster filename
    push si
    push di

    ; copy string from ds:si -> es:di
    lea si,[SAVE_ROSTER]        ; ds:si -> roster filename
    mov di,dx                   ; es:dx -> destination
    call COPY_SAVE_FILENAME

    pop di
    pop si
    ret


GET_MOONGATE_COORDS:
    ; parameters:
    ;  es:dx = destination addr of moongate coords
    ; returns:
    ;  es:dx -> moongate coords
    pushf
    push cx
    push si
    push di

    ; set ds:si -> first moongate x coords (w/i mod)
    lea si,[XY_MOONGATE_TABLE]
    ; set es:di = destination addr of moongate coords
    mov di,dx

    ; copy x values from ds:si -> es:di
    cld
    mov cx,0x0008
  GET_MOONGATE_COORDS_X:
    movsb
    inc si ; skip y coord
    loop GET_MOONGATE_COORDS_X

    ; set ds:si -> first moongate y coord (w/i mod)
    lea si,[XY_MOONGATE_TABLE+0x01]

    ; copy y values from ds:si -> es:di
    mov cx,0x0008
  GET_MOONGATE_COORDS_Y:
    movsb
    inc si ; skip x coord
    loop GET_MOONGATE_COORDS_Y

    pop di
    pop si
    pop cx
    popf
    ret


GET_START:
    ; returns:
    ;  al = x coordinate, ah = y coordinate
    mov al,[XY_START+0x00]
    mov ah,[XY_START+0x01]
    ret


GET_NEW_MOON_TOWN_OFFSET:
    ; returns:
    ;  bx = offset to town that appears during new moons

    pushf
    push ax
    push cx

    ; set bl = index of new moons town
    mov bl,[IDX_NEW_MOONS_TOWN]
    call GET_POI_BY_OFFSET

    ; set bx = x coordinate
    mov bh,0x00
    mov bl,al

    ; set al = y coordinate
    mov al,ah

    ; set ax = offset to row
    mov cl,0x40
    mul cl

    ; set bx = offset to town
    add bx,ax

    pop cx
    pop ax
    popf
    ret


GET_POI_BY_OFFSET:
    ; parameters:
    ;  bl = poi number
    ; returns:
    ;  al = poi x coordinate, ah = poi y coordinate

    pushf
    push bx

    ; bx = offset into poi table
    mov bh,00
    shl bx,1

    ; set ax = x/y coordinates
    mov al,[bx+XY_POI_TABLE+0x00]
    mov ah,[bx+XY_POI_TABLE+0x01]

    pop bx
    popf
    ret


GET_SNAKE_TELEPORT:
    ; parameters:
    ;  al = current x, ah = current y
    ; returns:
    ;  ax = coords to teleport to, 0xffff (-1) if no teleport

    pushf
    push bx
    push dx

    ; get first teleport location (source)
    mov bl,[XY_TELEPORT+0x00]
    mov bh,[XY_TELEPORT+0x01]
    ; get second teleport location (destination)
    mov dl,[XY_TELEPORT+0x02]
    mov dh,[XY_TELEPORT+0x03]

    ; if matches, return dx (destination)
    cmp ax,bx
    jz GET_SNAKE_TELEPORT_RETURN

    ; swap source/destination
    xchg bx,dx

    ; if matches, return dx (destination)
    cmp ax,bx
    jz GET_SNAKE_TELEPORT_RETURN

    ; otherwise, no teleport for you!
    mov dx,0xffff

  GET_SNAKE_TELEPORT_RETURN:
    ; set ax = return value
    mov ax,dx
    pop dx
    pop bx
    popf
    ret


IS_EXOTIC_WEAPON:
    ; parameters:
    ;  al = current x, ah = current y
    ; returns:
    ;  flags = z if exotics
    push dx
    ; set dx = location of exotic weapon
    mov dl,[XY_EXOTIC_WEAPON+0x00]
    mov dh,[XY_EXOTIC_WEAPON+0x01]
    ; do compare
    cmp ax,dx
    ; return with flags
    pop dx
    ret


IS_EXOTIC_ARMOR:
    ; parameters:
    ;  al = current x, ah = current y
    ; returns:
    ;  flags = z if exotics
    push dx
    ; set dx = location of exotic armor
    mov dl,[XY_EXOTIC_ARMOR+0x00]
    mov dh,[XY_EXOTIC_ARMOR+0x01]
    ; do compare
    cmp ax,dx
    ; return with flags
    pop dx
    ret


GET_CASTLE_DEATH:
    ; returns:
    ;  al = x coordinate, ah = y coordinate
    push bx

    ; set bl = index of castle death
    mov bl,[IDX_CASTLE_DEATH]
    call GET_POI_BY_OFFSET

    pop bx
    ret


GET_PRAY_LOCATION:
    ; returns:
    ;  al = x coordinate of town, ah = y coordinate of town
    ;  bl = x coordinate w/i town, bh = y coordinate w/i town

    ; set bl = index of pray town
    mov bl,[IDX_TOWN_PRAY]
    call GET_POI_BY_OFFSET

    ; set bx = coordinates of pray location
    mov bl,[XY_PRAY+0x00]
    mov bh,[XY_PRAY+0x01]

    ret


RESET_WORLD_MAP:
    ; returns:
    ;  signed flag = set if error, unset if successful

    push ax
    push bx
    push cx
    push dx
    push di
    push es

    push ds
    pop es
    lea dx,[TEMP_FILENAME]
    call GET_WORLD_STR     ; es:dx -> world map save filename

    ; save filename ptr in bx
    mov bx,dx

    ; load backup map file
    mov al,0x01
    mov cx,0x0000
    lea dx,[MAP_WORLD_MASTER]
    call LOAD_FILE

    ; check for error
    cmp ax,0xffff
    jz RESET_WORLD_MAP_ERROR

    ; save backup map file at ax:0000 to map file
    mov es,ax
    mov di,0x0000
    mov dx,bx        ; ds:dx -> world map filename
    call SAVE_FILE

    ; check for error
    cmp ax,0xffff
    jz RESET_WORLD_MAP_ERROR2

    test al,0x00    ; sf = false (success)

  RESET_WORLD_MAP_FREE:
    ; free it
    mov ax,es
    call FREE_MEMORY

  RESET_WORLD_MAP_DONE:
    pop es
    pop di
    pop dx
    pop cx
    pop bx
    pop ax
    ret

  RESET_WORLD_MAP_ERROR:
    or al,0x00    ; sf = true (error)
    jmp RESET_WORLD_MAP_DONE

  RESET_WORLD_MAP_ERROR2:
    or al,0x00    ; sf = true (error)
    jmp RESET_WORLD_MAP_FREE


IS_WORLD_MODIFIED:
    ; returns:
    ;  carry flag = set if modified, unset if unmodified
    ;  signed flag = set if error, unset if successful

    push ax
    push cx
    push dx
    push si
    push di
    push ds
    push es

    ; set ds:dx = es:dx -> temp space for save filenames
    push ds
    pop es
    lea dx,[TEMP_FILENAME]

    call GET_WORLD_STR      ; es:dx -> world map save filename

    ; load map save file @ ds:dx
    mov al,0x01
    mov cx,0x0000
    call LOAD_FILE

    ; check for error
    cmp ax,0xffff
    jz IS_WORLD_MODIFIED_ERROR

    ; set es:di = map file
    mov es,ax
    mov di,0x0000

    ; load backup map file
    mov al,0x01
    mov cx,0x0000
    lea dx,[MAP_WORLD_MASTER]
    call LOAD_FILE

    ; check for error
    cmp ax,0xffff
    jz IS_WORLD_MODIFIED_ERROR

    ; set ds:si = backup map file
    mov ds,ax
    mov si,0x0000

    cld
    repz cmpsb

    ; if we stop comparing b/c not equal, set carry and return
    jnz IS_WORLD_MODIFIED_TRUE

    test al,0x00    ; sf = false (success)
    clc             ; cf = false (unmodified)
    jmp IS_WORLD_MODIFIED_FREE_MAPS

  IS_WORLD_MODIFIED_TRUE:
    test al,0x00    ; sf = false (success)
    stc             ; cf = true (modified)

  IS_WORLD_MODIFIED_FREE_MAPS:
    ; free backup map file
    mov ax,es
    call FREE_MEMORY

  IS_WORLD_MODIFIED_FREE_MAP:
    ; free map file
    mov ax,ds
    call FREE_MEMORY

  IS_WORLD_MODIFIED_DONE:
    pop es
    pop ds
    pop di
    pop si
    pop dx
    pop cx
    pop ax
    ret

  IS_WORLD_MODIFIED_ERROR2:
    or al,0xff      ; sf = true (error)
    jmp IS_WORLD_MODIFIED_FREE_MAP

  IS_WORLD_MODIFIED_ERROR:
    or al,0xff      ; sf = true (error)
    jmp IS_WORLD_MODIFIED_DONE


RESET_PARTY:
    ; returns:
    ;  sf = true on error, false on success

    push cx
    push dx
    push es

    push ds
    pop es
    lea dx,[TEMP_FILENAME]
    call GET_PARTY_STR     ; es:dx -> world map save filename

    mov cx,0x0112
    call CREATE_EMPTY_FILE

    pop es
    pop dx
    pop cx
    ret


RESET_ROSTER:
    ; returns:
    ;  sf = true on error, false on success

    push cx
    push dx
    push es

    push ds
    pop es
    lea dx,[TEMP_FILENAME]
    call GET_ROSTER_STR     ; es:dx -> world map save filename

    mov cx,0x0600
    call CREATE_EMPTY_FILE

    pop es
    pop dx
    pop cx
    ret


CREATE_EMPTY_FILE:
    ; params:
    ;  cx = file size
    ;  ds:dx -> file name
    ; returns:
    ;  sf = true on error, false on success

    push ax
    push bx
    push cx
    push di
    push es

    ; set bx = file size
    mov bx,cx

    ; allocate memory segment
    mov ax,cx
    call ALLOCATE_MEMORY

    ; check for error
    cmp ax,0xffff
    jz CREATE_EMPTY_FILE_ALLOC_ERROR

    ; initialize space to 0x00
    cld
    mov es,ax
    mov di,0x0000
    mov al,0x00
    rep stosb

    ; save file to disk
    mov cx,bx
    mov di,0x0000
    call SAVE_FILE

    ; check for error
    cmp ax,0xffff
    jz CREATE_EMPTY_FILE_SAVE_ERROR

    test al,0x00    ; sf = false (success)

  CREATE_EMPTY_FILE_FREE:
    ; free memory segment
    mov ax,es
    call FREE_MEMORY

  CREATE_EMPTY_FILE_DONE:
    pop es
    pop di
    pop cx
    pop bx
    pop ax
    ret

  CREATE_EMPTY_FILE_ALLOC_ERROR:
    or al,0xff      ; sf = true (error)
    jmp CREATE_EMPTY_FILE_DONE

  CREATE_EMPTY_FILE_SAVE_ERROR:
    or al,0xff      ; sf = true (error)
    jmp CREATE_EMPTY_FILE_FREE


GET_REPL_STRING:
    ; returns a replacement string if provided by the mod
    ; params:
    ;  si = source string address
    ;  es:di -> space to store target string
    ; returns:
    ;  zf = set if no change; clear if es:di populated
    ;  es:di -> populated target string (if zf clear)

    push bx
    push cx

    lea bx,[STRING_TABLE]
    mov cx,[STRING_TABLE_COUNT]

    ; if table size is 0, just return
    and cx,cx
    jz GET_REPL_STRING_NO_MATCH

    ; search string table for source address
  GET_REPL_STRING_SEARCH:
    ; check for match
    cmp si,[bx]
    jz GET_REPL_STRING_MATCH
    ; no match, keep iterating
    add bx,0x04                     ; inc 1 dword for next string table entry
    loop GET_REPL_STRING_SEARCH

    ; no match was found - set zero flag before returning
    cmp ax,ax
    jmp GET_REPL_STRING_NO_MATCH

  GET_REPL_STRING_MATCH:
    ; a match was found, copy data to es:di
    push si
    mov si,[bx+02]
    call STRCPY
    pop si

    ; clear zero flag before returning
    or bl,0x01

  GET_REPL_STRING_NO_MATCH:
    pop cx
    pop bx
    ret


include "../common/strcpy.asm"
include "../common/loadfile.asm"
include "../common/savefile.asm"