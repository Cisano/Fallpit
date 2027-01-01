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

;;;;;;;;;;;;;;;;;;;;;
; MACRO Disegna GRP0 ;
        MAC DRAW_GRP0_MACRO
        
        ldy CursorFrame_GRP0
        lda (PntrGRP0_low),y

        cpx CursorScanLineY_GRP0
        sta WSYNC
        bne .exit    ; controlla il risultato di cpx
        ;ldy CursorFrame_GRP0
        ;lda (PntrGRP0_low),y
        sta GRP0
        lda ColorFrame0,y
        sta COLUP0
        beq .exit    ; quando a zero GRP0 è terminato
        inc CursorFrame_GRP0
        inc CursorScanLineY_GRP0
.exit
        ENDM
; Fine MACRO Disegna GRP0 ;
;;;;;;;;;;;;;;;;;;;;;
; MACRO Disegna GRP0+GRP1 ;
        MAC DRAW_GRP0_GRP1_GENERIC_MACRO
        ldy CursorFrame_GRPX
        lda (PntrGRP1_low),y
        beq .sprt0
        inc CursorFrame_GRPX
        ;inc CursorY_GRP1
        ;stx ENAM1
.sprt0
        ldy CursorFrame_GRP0
        cpx CursorScanLineY_GRP0
        sta WSYNC
        sta GRP1;,2;,tempx
        bne .exit    ; controlla il risultato di cpx
        lda (PntrGRP0_low),y
        sta GRP0
        lda ColorFrame0,y
        sta COLUP0
        beq .exit
        inc CursorFrame_GRP0
        inc CursorScanLineY_GRP0
.exit
        ENDM
; Fine MACRO 
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MAC DRAW_THIRD_BLACK_LINE_MACRO
        ldy CursorFrame_GRP0
        lda (PntrGRP0_low),y    ; carico i dati e li scrivi dopo WSYNC 
        sta Temp                ; salvo questi in Temp perchè richedono più cicli
        lda ColorFrame0,y       ; carico il colore nell'ACCUMULATORE e lo scrivo dopo WSYNC 
        ldy #0 ;#BLACK
        sta WSYNC
        ;sty ENAM1	        ; spengo missile1
        ;sty GRP1                ; spengo GRP1
        sty COLUPF
        cpx CursorScanLineY_GRP0
        bne .exit              ; controlla il risultato di cpx
        sta COLUP0              ; valore dentro ACCUMULATORE
        lda Temp
        sta GRP0
        beq .exit               ; quando a zero GRP0 è terminato
        inc CursorFrame_GRP0
        inc CursorScanLineY_GRP0
.exit
        ENDM
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MAC DRAW_FORTH_BLACKLINE_AND_GROUND_MACRO
        ;riga nera
        sta WSYNC
        ldy #0 ;#BLACK
	sty ENAM1	        ;spengo missile1
        sty COLUPF
        sty GRP0
        sty GRP1
        lda #$ff ;aggiunta per coprire eventuali buchi
        sta PF2
        inx
        ;riga con colore piastrelle
        sta WSYNC
        lda #COLOR_PRE_GROUND ;carico colore pf
        sta COLUPF
        inx
        ;terreno finale
;.ScanLoop
        sta WSYNC
        lda #COLOR_GROUND ;carico colore pf
        sta COLUPF
        lda #19
        sta TIM8T
        COLLISSIONE_LINGOTTI_MACRO
        inx
        inx
.loopa
        lda INTIM
        bne .loopa
.ScanLoop
        sta WSYNC
        inx
	cpx #160
	bne .ScanLoop
.Esci
        ENDM
; Fine MACRO

;;;;;;;;;;;;;;;;;;;;;
        MAC DRAW_GRP0_SET_MISSILE_MACRO

        ldy CursorFrame_GRP0
        lda (PntrGRP0_low),y    ; carico i dati e li scrivi dopo WSYNC 
        sta Temp                ; salvo questi in Temp perchè richedono più cicli
        lda ColorFrame0,y       ; carico il colore nell'ACCUMULATORE e lo scrivo dopo WSYNC 
        ;ldy #2
        sta WSYNC
	ldy PresenzaMuro
        sty ENAM1	        ; spengo missile1
        cpx CursorScanLineY_GRP0
        bne .Esci               ; controlla il risultato di cpx
        sta COLUP0              ; valore dentro ACCUMULATORE
        lda Temp
        sta GRP0
        beq .Esci               ; quando a zero GRP0 è terminato
        inc CursorFrame_GRP0
        inc CursorScanLineY_GRP0
.Esci
        ENDM
; Fine MACRO

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; MACRO Disegna GRP0+PF prima linea per effetto profondità ;
        MAC DRAW_GRP0_PF_FIRSTLINE_MACRO

        lda #COLOR_PRE_GROUND ; carico colore pf
        cpx CursorScanLineY_GRP0
        sta WSYNC
        sta COLUPF
        bne .Esci    ; controlla il risultato di cpx
        ldy CursorFrame_GRP0
        lda (PntrGRP0_low),y
        sta GRP0
        lda ColorFrame0,y
        sta COLUP0
        beq .Esci
        inc CursorFrame_GRP0
        inc CursorScanLineY_GRP0
.Esci
        ENDM
; Fine MACRO Disegna GRP0+PF Livello2;

;;;;;;;;;;;;;;;;;;;;;
; MACRO Disegna GRP0 ;
        MAC DRAW_GRP0_PF_GROUND_MACRO
        ; cambio colore primo ripiano dove si corre	
        lda #COLOR_GROUND ; carico colore pf
        cpx CursorScanLineY_GRP0
        sta WSYNC
        sta COLUPF
        bne .Esci    ; controlla il risultato di cpx
        ldy CursorFrame_GRP0
        lda (PntrGRP0_low),y
        sta GRP0
        lda ColorFrame0,y
        sta COLUP0
        beq .Esci    ; quando a zero GRP0 è terminato - se ho razzo non va bene
        inc CursorFrame_GRP0
        inc CursorScanLineY_GRP0
.Esci
        ENDM
; Fine MACRO Disegna GRP0 ;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; MACRO primo pezzo playfield
        MAC PF_SOPRA_MACRO
        sta WSYNC
        lda #COLOR_GROUND
        sta COLUPF
        lda #$ff
        sta PF0
        sta PF1
        sta PF2
;fine  prima riga
        ENDM
; Macro per disegnare PUNTEGGIO-ENERGIA
; dovrebbe prendere 10 linee      

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; disegno le stalagtiti        
        MAC DRAW_STALACTITES_MACRO
.rimanenza
        sta WSYNC	; sync w/ scanline
        inx
        cpx #17
        bne .rimanenza
        ldy #0
        ;primo e settimo schermo hanno stalagtiti diverse
        lda NrScreen
        beq .preEnd
        cmp #7
        beq .preEnd
        ldy #9
        ;da commentare se non voglio far cambiare la forma delle stalattiti a schermi alterni
        ;alterna schermi con stalagtiti
        clc
        lda NrScreen
        ror
        bcc .preEnd ; seleziono lo schermo in base a pari e dispari
        ldy #18
        ;da commentare se non voglio far cambiare la forma delle stalattiti a schermi alterni
.preEnd
        sta WSYNC
        lda #COLOR_STALACTITES
        sta COLUPF
        lda Stalactites,y
        sta PF0
        iny
        lda Stalactites,y
        sta PF1
        iny
        lda Stalactites,y
        sta PF2
        iny
        inx
        cpx #20
        bne .preEnd
.end       
        ENDM
; end MACRO;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; MACRO Cambia schermo quando FALLPIT raggiunge i limiti
; Viene aggiornato solo PF2
        MAC CHANGE_SCREEN_MACRO
        ;ldy NrScreen ; passa il valore a cursore per scandagliare il vettore WhichPF2
        ldy CursorNumScreen
        lda WhichPF2,y ;PlayfieldDataPF2,y
	sta PF2_ram ;verrà usato quando è il momento, in mezzo allo schermo
        ENDM

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; MACRO Posiziona FALLPIT ad ogni fotogramma
        MAC POSITIONING_FALLPIT_MACRO
        ldy #0 ;passo il GRP0
	lda XposGRP0
	sta Temp ; viene passata come paramentro alla subroutine PosizionaElementi
        ENDM

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; MACRO Posiziona PORTALE
        MAC POSITIONING_PORTAL_MACRO
        ;posiziona GRP1-PORTALE
        lda #$35 ; 3 per larghezza 8px M1(muro) - 5 per doppia grandezza GRP1
        sta NUSIZ1
	ldy #1 ;passo il GRRP1
        lda NrScreen
        sta REFP1 ; se schermo zero ho già nell'accumulatore il valore
        ;if zero
        beq .screenZero
        ;else
        lda #8  ; altrimenti imposto il riflesso
        sta REFP1
        lda #X_PORTAL_DOWN ; posizione X portale all'ottavo schermo
        jmp .storeData
.screenZero
	lda #X_PORTAL_UP ; coordinate dove deve apparire
.storeData        
	;viene elaborato da PositionElement cosa c'è nell'accumulatore 
        ENDM

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; MACRO Generatore di Onde - ad ogni tot punto a un diverso PF in memoria creando l'illusione del movimento
        MAC WAVES_GENERATOR
        lda TimerWaves
        ldy #0
        cmp #15
        bmi .primaOnda
        ldy #6
        cmp #30
        bmi .primaOnda
        ldy #12
        cmp #45
        bmi .primaOnda
        ldy #6
        cmp #60
        bmi .primaOnda
        ldy #0;#18
        cmp #75
        bmi .primaOnda
        ldy #24;#6
        cmp #90
        bmi .primaOnda
        
        ldy #18
        cmp #105
        bmi .primaOnda
        ldy #24
        cmp #120
        bmi .primaOnda
        lda #0
        sta TimerWaves
.primaOnda
        lda Wave0,y
	sta WavePF0_L1
	iny
	lda Wave0,y
	sta WavePF1_L1
	iny
	lda Wave0,y
	sta WavePF2_L1
        iny
.secondaOnda
        lda Wave0,y
	sta WavePF0_L2
	iny
	lda Wave0,y
	sta WavePF1_L2
	iny
	lda Wave0,y
	sta WavePF2_L2
        inc TimerWaves   
.exit        
        ENDM

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; MACRO Caricatore GRP0 e sua precarica
; occupa 3 scanline questa macro
        MAC DRAW_GRP0_PRELOAD_GRP0_MACRO
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        ; messo qui perchè sotto non c'è tempo
        ldy IndiceY ; parametro passato prima della chiamata della macro
        lda XposGRP1,y ; coordinata X del GRP1
.noazzera
        sta Temp
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        ldy CursorFrame_GRP0
        lda (PntrGRP0_low),y
        sta WSYNC
        cpx CursorScanLineY_GRP0 ; era sopra a sta WSYNC, messo sotto perchè sbordava
        bne .exitFromHere    ; controlla il risultato di cpx
        sta GRP0
        lda ColorFrame0,y
        sta COLUP0
        beq .exitFromHere    ; quando a zero GRP0 è terminato
        inc CursorFrame_GRP0
        inc CursorScanLineY_GRP0
.exitFromHere
        inx
        stx TempX ; memorizzo x perchè devo usare il registro x per una operazione veloce
        ;precarico i registri del GRP0 e COLUP0
        ldy CursorFrame_GRP0
        lda (PntrGRP0_low),y
        cpx CursorScanLineY_GRP0
        bne .preEsci
        tax ;sta GRP0
        lda ColorFrame0,y
        tay ;sta COLUP0
        beq .exit
        inc CursorFrame_GRP0
        inc CursorScanLineY_GRP0
        jmp .exit
.preEsci
        ldx #0 ;pulisco GRP0 - perchè devo farlo???????
        ;ldy #0
.exit
        lda Temp
        sec
        sta WSYNC
        ;bit 0
        ;sec
        stx GRP0
        sty COLUP0
.DivideLoop
        sbc #15		; subtract 15
        bcs .DivideLoop	; branch until negative
        eor #7		; calculate fine offset
        asl
        asl
        asl
        asl
        sta RESP1	; fix coarse position
        sta HMP1
        ldx TempX ; ricarico x perchè usato sopra
        inx
        ;tutto come sopra solo che qui c'è HMOVE

        sta WSYNC
        sta HMOVE
        ldy CursorFrame_GRP0
        lda (PntrGRP0_low),y
        cpx CursorScanLineY_GRP0 ; da qui c'è problema di sbordare alla linea successiva in base a dove si trova GRP1
        bne .esc    ; controlla il risultato di cpx
        sta GRP0
        lda ColorFrame0,y
        sta COLUP0
        beq .esc    ; quando a zero GRP0 è terminato
        inc CursorFrame_GRP0
        inc CursorScanLineY_GRP0
.esc
        ENDM

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;verifica se passare di livello se ha tutti i lingotti e le coordinate sono sul portale
        MAC VERIFY_END_LEVEL_MACRO
        lda BooleanPassaggioTraLivelli;YposGRP0
        beq .forward
        inc TimerPauseLevel
        lda TimerPauseLevel
        beq .initializeLevel ;se è a ZERO, inizializza livello senza Harry
        cmp #$fe ;GRP0 va riposizionato un fotogramma prima della inizializzazione livello, altrimenti Harry cade per la non collisione con PF
        beq .updateCoordGRP0
        jmp .exit
.forward
        lda NrScreen
        cmp #7          ;verifico se sono all'ultimo schermo
        bne .exit
        lda TotGoldTaken
        cmp #GOLD_TO_PASS_LEVEL;lingotti che devono essere presi per passare di livello e sparire al portale
        bne .exit
        lda XposGRP0
        cmp #COORD_ENTRY_PORTAL ;arriva sul portale e potrebbe sparire dal video
        bne .exit
        ;deve anche essere nel Livello2
        lda #COORD_Y_FIRST_LEVEL
        cmp YposGRP0
        bcs .exit
        ;altrimenti non può sparire
        lda #0
        sta YposGRP0 ;lo faccio sparire dalla visuale
        sta TotGoldTaken ;azzero la variabile
        lda #PAUSE_AMONG_LEVELS ;da modificare per la versione PAL aumentandolo
        sta TimerPauseLevel
        sta BooleanPassaggioTraLivelli
        sta BooleanSuonoPassaggioLivello
        jmp .exit
        ;emetti suono

.updateCoordGRP0
        lda #COORD_Y_FIRST_LEVEL ;ripristino le coordinate di partenza
        sta YposGRP0
	lda #COORD_EXIT_PORTAL
	sta XposGRP0
        jmp .exit
.initializeLevel
        lda #0
        sta NrScreen ;riparte dallo schermo 0
        sta BooleanPassaggioTraLivelli
        sta BooleanJump
        inc NrLevel
        ;;;;;;;;;;;;;;
        ldy NrLevel
        lda TableStepIncreaseLevel,y ;leggo valore per evitare la moltiplicazione in LOAD_ATTENDANCE_PACKAGES_MACRO
        sta StepIncreaseLevel
        ;lda #%10000000 ;riposizione cursore per controllo lingotti
        ;sta CursorForGold
        inc CursorNumScreen ;altrimenti mi rimane indietro di 1 elemento
.exit
        ENDM

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MAC PLAY_PAKAL_SYMPHONY_MACRO
        ;lda #VolumeGioco ;imposto i volumi - lo faccio qui perchè a inizio codice crea rumore nel reset
        ;sta AUDV0
        ;sta AUDV1

        stx TempX
        ;volume già impostato in SUONA_MACRO
        ldy CursorSound0
        ldx CursorSound1
        
        lda FineGiocoCanale0,y
        cmp #$ff
        bne .canale0
        lda #0 ;spengo l'audio per non avere il tak al reset
        sta AUDV0
        sta AUDV1
        jmp .fineSuoni

.canale0
        lda TempoMusic0
        bne .canale1
        lda FineGiocoCanale0,y
        sta AUDC0
        iny
        lda FineGiocoCanale0,y
        sta AUDF0
        iny
        lda FineGiocoCanale0,y
        sta TempoMusic0
        iny
.canale1
        dec TempoMusic0

        lda TempoMusic1
        bne .preFine
        lda FineGiocoCanale1,x
        sta AUDC1
        inx
        lda FineGiocoCanale1,x
        sta AUDF1
        inx
        lda FineGiocoCanale1,x
        sta TempoMusic1
        inx
.preFine
        dec TempoMusic1

        sty CursorSound0
        stx CursorSound1
.fineSuoni
        lda TempX
        tax
        ENDM
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; MACRO Generatore di suoni
        MAC SUONA_MACRO
        ;imposto volumi dei 2 canali
        lda BooleanGameOver
        beq .noEndGame
        ;fine gioco, spengo i canali audio
        lda #0
        sta AUDV0
        sta AUDV1
        sta AUDC0
        sta AUDC1
        sta AUDF0
        sta AUDF1
        jmp .end
.noEndGame
        ;stx TempX ;salvo x
        ;x e y passati alla subroutine musicAndSounds
        ;lda #$09 ;imposto i volumi - lo faccio qui perchè a inizio codice crea rumore nel reset
        ;sta AUDV0
        ;sta AUDV1
;;;;;;;;;
;CANALE 0
        ldx #0
        lda TempoMusic0 ;se il suono è avviato lo continua fino a che la durata della nota non va a zero
        beq .caduta
        dec TempoMusic0
        bne .canale1 ;se la nota viene suonata tutta, entra nella subroutine e ne suona un'altra
        jsr musicAndSounds
        jmp .canale1

.caduta
        lda BooleanSoundFall ;attivata dentro preHarryStaFermo di joystick_macro
        beq .salto
        lda #COORD_Y_SECOND_LEVEL ;se non faccio questo controllo suonerebbe per tutta la caduta
        cmp YposGRP0 ;se è arrivato in fondo allora... può fare rumore
        bne .salto
        stx BooleanSoundFall ;lo azzero con la x inizializzata sopra
        lda #21 ;HarryCade
        sta CursorSound0
        jsr musicAndSounds
        jmp .canale1

.salto
        lda BooleanSuonoSalto ;attivata dentro Controlla_Fuoco_Joy0 di joystick_macro
        beq .canale1
        lda #0 ;SoundEffect - HarrySalta
        sta BooleanSuonoSalto
        sta CursorSound0
        jsr musicAndSounds

;;;;;;;;;
;CANALE 1
.canale1
        ldx #1
        lda TempoMusic1 ;se il suono è avviato, lo continua fino a che la durata della nota non va a zero
        beq .enterPortal
        dec TempoMusic1
        bne .end
        jsr musicAndSounds
        jmp .end

.enterPortal
        lda BooleanSuonoPassaggioLivello
        beq .gold
        lda #0
        sta BooleanSuonoPassaggioLivello ;lo azzero con la x inzializzata sopra
        lda #51 ;HarryPassaLivello
        sta CursorSound1 ;CursoreMusica,x
        jsr musicAndSounds
        jmp .end
.gold
        lda BooleanGoldTaken
        beq .continue
        lda #0
        sta BooleanGoldTaken ;lo azzero con la x inzializzata sopra
        lda #27 ;HarryPrendeLingotto
        sta CursorSound1 ;CursoreMusica,x
        jsr musicAndSounds
        jmp .end

.continue
        lda NrScreen
        beq .turnOffCH1 ; se schermo zero non suona se collide con portale
        cmp #7
        beq .turnOffCH1 ; idem come sopra
        lda #%10000000 ; se non c'è collisione tra GRP0 e GRP1 l'energia NON si decrementa
        bit CXPPMM
        beq .turnOffCH1

.collisions
        lda #$0a
        sta AUDC1
        lda #7
        sta AUDF1
        jmp .end

.turnOffCH1
        lda #0
        sta AUDC1
        sta AUDF1

.end
        ;ldx TempX ;ripristino x
        ENDM
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;show ladder
        MAC LADDER_YES_NO_MACRO
        lda BooleanLadder
        beq .noLadder
        stx ENAM1
.noLadder
        ENDM
