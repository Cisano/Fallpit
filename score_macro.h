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

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MAC ENERGY_COUNTER_MACRO
;PosizionamentoPunteggio
        lda #X_POSITION_SCORE ; Coordinate energy   
;posizionamento fine        
        sta WSYNC	; start a new line
        sec		; set carry flag
.DivideLoop
	sbc #15		; subtract 15
	bcs .DivideLoop	; branch until negative
	eor #7		; calculate fine offset
	asl
	asl
	asl
	asl

        sta RESP0 ; fix coarse position
        sta RESP1
        sta HMP0 ; set fine offset
        lda #$60
        sta HMP1
        inx ; +2

;fine seconda riga
;creo le onde
        sta WSYNC	; sync w/ scanline
        sta HMOVE	; apply fine offsets
;;;;;;;;;;;;;;;;
        ;prima onda
        lda #COLOR_WATER
        sta COLUPF
        lda WavePF0_L1
        sta PF0
        lda WavePF1_L1
        sta PF1
        lda WavePF2_L1
        sta PF2
        inx
        ;seconda onda
        sta WSYNC
        lda WavePF0_L2
        sta PF0
        lda WavePF1_L2
        sta PF1
        lda WavePF2_L2
        sta PF2
        inx
;;;;;;;;;;;;;;;;;;
;end waves
;se voglio levarle riaggancio dopo sta HMOVE a lda #$00 sta COLUPF
;inizio timer di 4 linee
        lda #38
        sta TIM8T
        
        sta WSYNC

        lda #COLOR_WATER ;  e faccio il BK con il colore di sfondo
        sta COLUBK

        lda #COLOR_SCORE
        sta COLUP0      ; punteggio
        sta COLUP1      ; punteggio
        lda #$31        ; missile GRANDE!
        sta NUSIZ0      ; 2 copie
        sta NUSIZ1      ; 2 copie

        ldy #$00        ; blocco il riflesso sprite
        sty REFP1
        sty REFP0
        lda #8       ; scanline da fare
        sta Temp     ; lo uso per calcolare le scanline invece della X

; definisco i numeri del contatore in azione
        ;sta WSYNC
        lda #0 ;azzero il PF così non ho collisioni tra punteggio e PF
        sta PF0
        sta PF1
        sta PF2
        ; ATTENZIONE
        ; se stava fuori, dopo controllo collisione, causava baco rarissimo
        ; se l'energia arrivava a zero e nel fotogramma successivo non c'era collisione
        ; non verificava se l'energia era a zero e si continuava a giocare 
        lda FirstDigit
        clc
        adc SecondDigit
        clc
        adc ThirdDigit
        ;controllo game over
        bne .notGameOver ; se non è a zero l'energia continua a decrementare
        lda #1 ; energia a zero...
        sta BooleanGameOver ; ...imposto il controllo booleano usato nella macro Joystick
        jmp .end ; salto evitando il decrementamento dell'energia e...
        ;... serve il sta WSYNC per non sballare la posizione verticale del punteggio
        ;fine controllo game over
        ; FINE ATTENZIONE
.notGameOver
        ; manipolare qui per incrementare l'energia anche
        lda BooleanFallpitFalls ; impostata a true dentro macro Joystick in "preHarryStaFermo"
        bne .inizioVerifica ; cadendo perde energia

        lda #%10000000 ; se non c'è collisione tra GRP0 e GRP1 l'energia NON si decrementa
        bit CXPPMM
        beq .end

        lda BooleanGoldTaken ;se collide col lingotto non perde energia, impostato in COLLISSIONE_LINGOTTI_MACRO
        bne .end

        ;se schermo zero o 7(8) non decrementa l'energia collidendo col portale
        lda NrScreen
	beq .end
	cmp #7
	beq .end
        ;se è zero, metto il 9 e decremento a cascata - se non è zero decremento e fine
        ;uso ldy per risparmiare istruzioni - se uso lda, cambiare cpy in cmp e prima mettere lda
;verifico prima cifra
.inizioVerifica
        lda ThirdDigit ;unità
        beq .decThirdDigit
        dec ThirdDigit
        jmp .end
.decThirdDigit
        lda #9
        sta ThirdDigit

;verifica seconda cifra
        lda SecondDigit ;decine
        beq .decSecondDigit
        dec SecondDigit
        jmp .end
.decSecondDigit
        lda #9
        sta SecondDigit

;verifica terza cifra
.firstDigit
        lda FirstDigit ;centinaia
        beq .end
        dec FirstDigit
        jmp .end ; evito il sta WSYNC sotto perchè fatto sopra se energia non è a zero
.end
; spazio tra la riga nera e le cifre
        inx
        inx
        inx
        inx
        stx TempX ; salvo X
        ; memorizzo i puntatori LOW e HI delle cifre
        ldy SecondDigit
        lda TablePtrNumLow,y
        sta PntrNUM2_LOW_RAM
        lda TablePtrNumHi,y
        sta PntrNUM2_HI_RAM

        ldy ThirdDigit
        lda TablePtrNumLow,y
        sta PntrNUM3_LOW_RAM
        lda TablePtrNumHi,y
        sta PntrNUM3_HI_RAM

        ldy FirstDigit
        lda TablePtrNumLow,y
        sta PntrNUM_low
        lda TablePtrNumHi,y
        sta PntrNUM_hi

        ldy #0
;fine timer di 4 linee
.Loopa  lda INTIM
        bne .Loopa

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; draw score
.ciclo
        sta WSYNC
        lda Heart,y
        sta GRP0
        ;guadagno tempo
        bit 0
        bit 0
        bit 0
        nop
        ;fine guadagno tempo
        lda (PntrNUM_low),y
        sta GRP1
        lda (PntrNUM2_LOW_RAM),y 
        tax
        lda (PntrNUM3_LOW_RAM),y
        ;nop
        ;nop
        clc           ; c'era nop ma cancello il carry per adc sotto, non si sa mai
        dec Temp ; decremento il contatore scanline
        stx GRP0
        sta GRP1
        iny     
        lda Temp
        bne .ciclo ; se arrivata a zero fine disegno punteggio
        sta GRP0      ; azzero i registri usando lo zero della Temp, salvando cicli
        sta GRP1
        
        ldx TempX ; ripesco X salvato

        txa
        adc #8        ; +11 - aggiungo le scanline usate
        tax           ; rimetto il numero delle scanline aggiornate nel regitro X
                      ; tutto questo per avere il modulo indipendente e posizionabile ovunque

        sta WSYNC
        ;posizionata in SHOW_GOLD_TAKEN_MACRO
        ;lda REFP0_ram
        ;sta REFP0
        lda #0
        sta BooleanFallpitFalls
        inx ; +14
        ENDM

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; visualizzo i lingotti presi
        MAC SHOW_GOLD_TAKEN_MACRO
        sta WSYNC
        inx
        lda #COLOR_GOLD
        sta COLUP0
        sta COLUP1
        ldy #0 ; mettendola qui, salvo una istruzione nel case
        lda TotGoldTaken
        beq .exit
        cmp #4
        beq .quattro
        cmp #3
        beq .tre

.unodue
        lda #0
        ;ldy #0 ; messa sopra
        jmp .opera
.tre
        lda #1
        ;ldy #0 ; messa sopra
        jmp .opera
.quattro
        lda #1
        ldy #$31
.opera
        sta WSYNC
        inx
        ;i lingotti 3 e 4 appariono solo se attivo la copia del GRP
        sta NUSIZ0
        sty NUSIZ1
        ldy #0

.draw
        sta WSYNC
        inx
        lda TotGoldTaken
        cmp #2
        bmi .soloGRP0
        lda Gold1,y
        sta GRP1
.soloGRP0
        lda Gold1,y
        sta GRP0
        iny
        cpy #9
        bne .draw
        lda #0
        sta GRP0
        sta GRP1
.exit
        ;ripristino il riflesso di Harry
        ;era in ENERGY_COUNTER_MACRO
        lda REFP0_ram
        sta REFP0
        ENDM
