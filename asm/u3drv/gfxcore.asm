; GFXCORE.ASM
; Author: Michael C. Maggio
;
; Ultima 3 Upgrade common graphics routines.


; ===== file handling functions here =====

LOAD_SHAPES_FILE:
    push bx
    push cx
    push dx

    lea dx,[SHAPES_FILE]
    lea bx,[SHAPES_ADDR]
    call LOAD_THEME_FILE

    ; return on error or already loaded
    jc LOAD_SHAPES_FILE_DONE
    jnz LOAD_SHAPES_FILE_DONE

    call PROCESS_GRAPHIC_DATA

    ; load moongate sprites if available
    lea dx,[MOONGATE_FILE]
    lea bx,[MOONGATE_ADDR]
    call LOAD_THEME_FILE

    ; continue on error or already loaded
    jc LOAD_SHAPES_FILE_NEXT
    jnz LOAD_SHAPES_FILE_NEXT

    call PROCESS_GRAPHIC_DATA

  LOAD_SHAPES_FILE_NEXT:
    ; load moongate sprites if available
    lea dx,[EXODUS_FILE]
    lea bx,[EXODUS_ADDR]
    call LOAD_THEME_FILE

    ; continue on error or already loaded
    jc LOAD_SHAPES_FILE_IGNORE_ERROR
    jnz LOAD_SHAPES_FILE_IGNORE_ERROR

    call PROCESS_GRAPHIC_DATA

  LOAD_SHAPES_FILE_IGNORE_ERROR:
    ; sprites files are optional, so don't error if they don't exist
    clc

  LOAD_SHAPES_FILE_DONE:
    pop dx
    pop cx
    pop bx
    ret


LOAD_CHARSET_FILE:
    push bx
    push cx
    push dx

    lea dx,[CHARSET_FILE]
    lea bx,[CHARSET_ADDR]
    call LOAD_THEME_FILE

    ; return on error or already loaded
    jc LOAD_CHARSET_FILE_DONE
    jnz LOAD_CHARSET_FILE_DONE

    call PROCESS_GRAPHIC_DATA

    lea dx,[MOONS_FILE]
    lea bx,[MOONS_ADDR]
    call LOAD_THEME_FILE

    ; return on error or already loaded
    jc LOAD_CHARSET_FILE_DONE
    jnz LOAD_CHARSET_FILE_DONE

    call PROCESS_GRAPHIC_DATA

  LOAD_CHARSET_FILE_DONE:
    pop dx
    pop cx
    pop bx
    ret


LOAD_BLANK_FILE:
    push bx
    push cx
    push dx

    lea dx,[BLANK_FILE]
    lea bx,[BLANK_ADDR]
    call LOAD_THEME_FILE

    ; return on error or already loaded
    jc LOAD_BLANK_FILE_DONE
    jnz LOAD_BLANK_FILE_DONE

    call PROCESS_GRAPHIC_DATA

  LOAD_BLANK_FILE_DONE:
    pop dx
    pop cx
    pop bx
    ret


LOAD_EXOD_FILE:
    push bx
    push cx
    push dx

    lea dx,[EXOD_FILE]
    lea bx,[EXOD_ADDR]
    call LOAD_THEME_FILE

    ; return on error or already loaded
    jc LOAD_EXOD_FILE_DONE
    jnz LOAD_EXOD_FILE_DONE

    call PROCESS_GRAPHIC_DATA

  LOAD_EXOD_FILE_DONE:
    pop dx
    pop cx
    pop bx
    ret


LOAD_ANIMATE_FILE:
    push bx
    push cx
    push dx

    lea dx,[ANIMATE_FILE]
    lea bx,[ANIMATE_ADDR]
    call LOAD_THEME_FILE

    ; return on error or already loaded
    jc LOAD_ANIMATE_FILE_DONE
    jnz LOAD_ANIMATE_FILE_DONE

    call PROCESS_GRAPHIC_DATA

  LOAD_ANIMATE_FILE_DONE:
    pop dx
    pop cx
    pop bx
    ret


LOAD_THEME_FILE:
	; parameters:
	;  bx => file address
	;  dx => graphic file name
	; returns:
	;  cf = clear on success, set on error
	;  cx = size in bytes

	push ax

	lea ax,[THEME_PREFIX]
	call LOAD_GRAPHIC_FILE_THEME

	pop ax
	ret


LOAD_GFX_DATA_FILE:
    pushf
    push ax
	push bx
	push cx
	push dx
	push si
	push di
	push ds
	push es

    lea dx,[GFX_DATA_FILE]
    lea bx,[TEMP_ADDR]
    call LOAD_THEME_FILE

	; if not found, just return
	jc LOAD_GFX_DATA_FILE_DONE

	; set es:di => start of local gfx data area
	push ds
	pop es
	lea di,[GFX_DATA]

	; set ds:si => start of gfx data file
	mov si,[bx]
	mov ax,[bx+0x02]
	mov ds,ax

	; move contents of file (18 bytes) to data area
	mov cx,GFX_DATA_SIZE
	rep movsb

	; free gfx data file
	push es
	pop ds
	lea bx,[TEMP_ADDR]
	call FREE_GRAPHIC_FILE

  LOAD_GFX_DATA_FILE_DONE:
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

