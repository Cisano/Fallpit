;Copyright 2022-2026 Cisano Carmelo
;
;This file is part of Fallpit!
;
;    Fallpit! is free software: you can redistribute it and/or modify
;    it under the terms of the GNU General Public License as published by
;    the Free Software Foundation, either version 3 of the License, or
;    (at your option) any later version.
;
;    Fallpit! is distributed in the hope that it will be useful,
;    but WITHOUT ANY WARRANTY; without even the implied warranty of
;    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
;    GNU General Public License for more details.
;
;    You should have received a copy of the GNU General Public License
;    along with Fallpit!.  If not, see <http://www.gnu.org/licenses/>.

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MAC BANK0_SWITCH_TRAMPOLINE
        lda $1FF9       ; do the bank switch
        rts             ; return to target
        ENDM
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MAC BANK1_SWITCH_TRAMPOLINE
        lda $1FF8       ; do the bank switch
        rts             ; return to target
        ENDM
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MAC GESTIONE_SUONO_SB
        ;set the address where I want to be after changing bank
        lda #>(gestioneSuono-1)
        pha
        lda #<(gestioneSuono-1)
        pha
        jmp BankSwitch0
        ENDM
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MAC TORNA_DA_GESTIONE_SUONO_SB
        lda #>(waveIt-1)
        pha
        lda #<(waveIt-1)
        pha
        jmp BankSwitch1
        ENDM
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MAC TITLE_SCREEN_SB
        lda #>(StartBank1-1)
        pha
        lda #<(StartBank1-1)
        pha
        jmp BankSwitch0
        ENDM
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MAC AVVIO_GIOCO_SB
        lda #>(setValues-1)
        pha
        lda #<(setValues-1)
        pha
        jmp BankSwitch1
        ENDM
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MAC VISUALIZZA_FACCIA_SB
        lda #>(showFace-1)
        pha
        lda #<(showFace-1)
        pha
        jmp BankSwitch0
        ENDM
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MAC TORNA_A_RIGA_NERA_SB
        lda #>(blackLine-1)
        pha
        lda #<(blackLine-1)
        pha
        jmp BankSwitch1
        ENDM
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MAC LAST_SCREEN_PAKAL
        lda #>(lastScreenPakal-1)
        pha
        lda #<(lastScreenPakal-1)
        pha
        jmp BankSwitch0
        ENDM
