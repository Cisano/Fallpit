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

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; MACRO animazione GRPX generico
        MAC ANIMATION_GRPX_MACRO
        inc FrqFrameGRPX
        lda FrqFrameGRPX
        and #%00001111 ; fisso un giro di numeri su cui basare l'alternanza dei fotogrammi
        sta FrqFrameGRPX
        cmp #%00000111 ;comparazione se minore di 7 il fotogramma0 è visualizzato
        bmi .frame0
        ;altrimenti visualizzo fotogramma1
        lda #8  ; se 8 preleverà i puntatori a TablePtrGrpxLow_
        jmp .frame1
.frame0        
        lda #0 ; se 0 preleverà i puntatori a TablePtrGrpxLow
.frame1
        sta Offset
.end
        ENDM

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; carico su 2 byte la presenza dei lingotti
; controllo il vettore WhoAppearsOnTheScreen solo nei livelli terra 
        MAC CARICA_PRESENZE_LINGOTTI_MACRO
        ldy #0
        lda #%10000000
        sta Temp
.cicla
        lsr Temp
        iny ;controllo a terra
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        ldx NrLevel
        lda TableWhoAppears_Low,x 
        sta PntrGRP1_low
        lda TableWhoAppears_Hi,x 
        sta PntrGRP1_hi
        lda (PntrGRP1_low),y ;WhoAppearsOnTheScreenL0,y

        ;lda WhoAppearsOnTheScreen,y
        and #%00000111
        cmp #1 ;valore assegnato al lingotto
        bne .other
        clc
        lda Temp
        adc PresenzaLingottoL1
        sta PresenzaLingottoL1
.other
        iny ;salto il livello aereo
        iny ;controllo a terra
 ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;       
        ldx NrLevel
        lda TableWhoAppears_Low,x 
        sta PntrGRP1_low
        lda TableWhoAppears_Hi,x 
        sta PntrGRP1_hi
        lda (PntrGRP1_low),y ;WhoAppearsOnTheScreenL0,y

        ;lda WhoAppearsOnTheScreen,y
        and #%00000111
        cmp #1 ;valore assegnato al lingotto
        bne .exit
        clc
        lda Temp
        adc PresenzaLingottoL2
        sta PresenzaLingottoL2
.exit
        iny
        cpy #24 ;6 schermi * 4 livelli
        bne .cicla

        ENDM
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; Spacchettizzo i dati se qualcosa appare o no. Non chi, ma i puntatori a chi
        MAC LOAD_ATTENDANCE_PACKAGES_MACRO
        ;se schermo zero o 7 (8) salta
        lda NrScreen
        beq .exit
        cmp #7
        beq .exit

        adc StepIncreaseLevel

        sta Temp ;moltiplicatore
        dec Temp ;decremento il numero schermo in modo da avere l'indice zero, nella tabella dei dati, per lo schermo uno
        lda #4   ;passo dei dati da leggere - 4 per volta per via dfelle 4 presenze per schermo
        sta Temp2 ;moltiplicando
;;;;;;;;;;;;;;;;;;;;;;;;;
    ; algoritmo moltiplicazione di White Flame https://codebase64.org/doku.php?id=base:8bit_multiplication_8bit_product
        lda #$00
        beq .enterLoop
.doAdd
        clc
        adc Temp
.loop:
        asl Temp
.enterLoop: ;For an accumulating multiply (.A = .A + num1*num2), set up num1 and num2, then enter here
        lsr Temp2
        bcs .doAdd
        bne .loop
;;;;;;;;;;;;;;;;

        ldy #0
        sty BooleanLadder; accertarsi se serve qui
        tax ;risultato moltiplicazione
.cicla
        ;istruzioni spostate dentro TORNA_DA_LETTURA_DATI_MACRO
        lda WhoAppearsOnTheScreen,x ;carico dati con questo ciclo for
        sta GRPX_1,y ;verrà poi offsettato per puntare al secondo fotogramma
        ;porto i 2 bit di sinistra a destra per creare una maschera per la velocità di movimento
        rol ;3 volte rol perchè al primo spostamento passa il carry
        rol
        rol ;spostando a destra è la strada più breve
        and #%00000011
        sta MovementSpeedMask1,y ;carico le velocità dei 4 sprite

;tentativo ladder
        cpy #1
        bne .continua
        lda GRPX_1,y
        and #%00000111
        cmp #2 ;verifico se deve apparire la ladder (che poi nella tabella 02 corrisponde alla flame)
        bne .continua
        sty BooleanLadder ;porto a true
        lda #0 ;per non far apparire un nemico se c'è la ladder, dato che la ladder è fatta dal Missile
        sta GRPX_1,y ;grazie a questo prende il colore dal primo elemento di ColorGRPX
;tentativo ladder

.continua
        ;carico le posizioni dei 4 GRPX
        stx TempX
        lda DaA,x
        sta Temp
        and #%00001111
        tax
        lda CoordinateDaA,x
        sta ArrivoUno,y
        lda Temp
        lsr
        lsr
        lsr
        lsr
        and #%00001111
        tax
        lda CoordinateDaA,x
        sta PartenzaUno,y
        ;calcolo la posizione del cursore facendo una media dei 2 punti Da A
        ;e lo assegno anche alle coordinate X del GRPX processato
        ;lda PartenzaUno,y ; già in accumulatore
        clc
        adc ArrivoUno,y
        lsr ; divido per 2
        sta XposGRP1,y ; lo piazzo a metà tra i 2 estermi
        lda #1 ; decide la direzione del cursore, se $ff valore negativo quindi va in senso contrario
        sta CursorSpringOne,y
        ; valutare se controllare carry per impostare cursore a ff
        ldx TempX ; ricarico x perchè usata per altri scopi nelle istruzioni sopra
        
        iny
        inx
        cpy #4 ; fatto per le presenze totali su schermo
        bne .cicla
.exit
        ENDM

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
    ;se uso 24 GRPX questa procedura posso eliminarla
        MAC UNPACK_MACRO_1
        ; IndiceY passato come parametro per sapere dove caricare il GRP1
        ; i GRPX_1 appaiono 4 per schermo, e l'indice Y mi serve per identificarli
        ; in base anche allo schermo corrente
        ldy IndiceY
        lda GRPX_1,y
        and #%00000111
        clc
        adc Offset ;offset (0 o 8) per la tabella puntatori al fotogramma successivo - ho dovuto creare una seconda tabella colore
        sta Temp
        ;sta CampanelloAllarmeCancellabili (tesori)
        lda GRPX_1,y
        ;traslo di 3, così scrivo direttamente dentro il registro per le copie multiple, azzerandolo senza controlli anche
        lsr
        lsr
        lsr
        and #%00000111
        ;aggiunta per avere il missile grande
        ;verificare cicli clock
        clc
        adc #$30
        ;;;;;;;;;;;;;;;;;;
        sta NUSIZ1
.exit
        ENDM
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;    
    ;definisco ogni volta i nuovi puntatori
    ;dentro Temp è memorizzato l'indice usato per identificare i puntatori alla grafica da visualizzare
        MAC UNPACK_MACRO_2
        ;memorizzato nella macro sopra
        ldy Temp ; ldy Temp - lda GRPX_1,y
        lda TablePtrGrpxLow,y
        sta PntrGRP1_low
        lda TablePtrGrpxHi,y
        sta PntrGRP1_hi
        lda ColorGRPX,y; se porto sopra evito il doppio vettore colore
        sta COLUP1
        ENDM

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; uso una maschera CursorForGold
; per verificare la presenza lingotto sui 2 livelli con le 2 variabili predisposte
; PresenzaLingottoL1 e PresenzaLingottoL2
        MAC GOLD_YES_NO_MACRO
        lda NrScreen ; se schermo zero esce. Altrimenti casini
        beq .exit
        ldx #0

        lda GRPX_2
        and #%00000111 ;devono esserci tutti i possibili GRPX per sapere se è 001 oppure 011 ecc
        cmp #1 ; i controlli verranno fatti solo se c'è il lingotto
        bne .verificaAltro ;se non c'è controlla altro
        lda PresenzaLingottoL1 ; se c'è verifico con maschera creata in base al numero di schermo
        and CursorForGold
        bne .verificaAltro ;se ci deve essere salta e va a controllare altro
        ;lda #0 ;altrimenti azzero il registro in modo che non appaia mouse
        stx GRPX_2

.verificaAltro
        lda GRPX_4
        and #%00000111 ;devono esserci tutti i possibili GRPX per sapere se è 001 oppure 011 ecc
        cmp #1 ; i controlli verranno fatti solo se c'è il lingotto
        bne .exit ;se non c'è allora esci
        lda PresenzaLingottoL2 ; se c'è verifico con maschera creata in base al numero di schermo
        and CursorForGold
        bne .exit ;se ci deve essere salta ed esce
        ;lda #0 ;altrimenti azzero il registro in modo che non appaia mouse
        stx GRPX_4
.exit
        ENDM

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; Controllo collisione lingotti
        MAC COLLISSIONE_LINGOTTI_MACRO
        ;verifico solo se lo schermo ha il lingotto
        ;CursorForGold controlla PresenzaLingottoL1 e 2, non mettere 2 lingotti (1 sopra e 1 sotto) nello stesso schermo
        ldy #0
        lda CursorForGold
        and PresenzaLingottoL1
        bne .continua
        ldy #1
        lda CursorForGold
        and PresenzaLingottoL2
        beq .end
.continua        
        bit CXPPMM
        bpl .end
        lda YposGRP0
        cpy #0
        beq .sopra
        cmp #COORD_Y_FIRST_BLACK_LINE
        bcc .end
        bcs .collisione
.sopra
        cmp #COORD_Y_FIRST_LEVEL+1
        bcs .end
        nop
.collisione
        ;verifico che sono al centro schermo
        ;il lingotto deve sempre essere al centro schermo, altrimenti non funziona
        ;mai 2 lingotti nello stesso schermo
        lda XposGRP0
        cmp #72 ;raggio di azione dal centro schermo 76 (72/86)
        bmi .end
        cmp #86
        bpl .end
        ;la porto a true senza lda #1
        sta BooleanGoldTaken;usato per il jingle e la collisione (che non decrementi energia)
        ;elimino la presenza lingotto tramite EOR - eor 1/1=0
        lda CursorForGold
        eor PresenzaLingottoL1,y ;Y assegnata a inizio macro
        sta PresenzaLingottoL1,y
        ;e incremento il contatore
        inc TotGoldTaken
.end
        ENDM
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; sposta a destra il cursore lingotto
; chiamato dalla macro joystick
; questo cursore mi consente di interrogare tramite AND
; i 2 byte dove sono memorizzate le presenza del lingotto
        MAC SPOSTA_DX_CURSORE_LINGOTTO_MACRO
        ;clc
        lsr CursorForGold
        clc
        ENDM
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; sposta a sinistra il cursore lingotto
; chiamato dalla macro joystick
; questo cursore mi consente di interrogare tramite AND
; i 2 byte dove sono memorizzate le presenza del lingotto
        MAC SPOSTA_SX_CURSORE_LINGOTTO_MACRO
        clc
        rol CursorForGold
        clc
        ENDM
