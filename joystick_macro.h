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

        MAC JOYSTICK_MACRO
verificaFaseScala
        ;se non sale le scale prosegue con possibile salto,
        ;altrimenti va a controllare il joystick, così non può saltare mentre è su ladder
        lda BooleanFaseScala ;se true vuol dire che è sulla ladder
        beq VerificaSeCade
        jmp Check_Joy0_Down ;se su ladder, salta il controllo Fuoco-Salto

VerificaSeCade
        ;primo controllo: se c'è collisione
        lda #%10000000 ;verifico collisione PF GRP0
        bit CXP0FB
        bne checkFireButton ;se c'è collisione può saltare o salta già
        ;non c'è collisione, quindi può cadere...

        ;se c'è la ladder non può cadere
        lda BooleanLadder ;se c'è la ladder, non cade e ci passa sopra
        bne checkFireButton

        ;se corre raso al suolo al primo livello (comparazione da Zero) può cadere
        lda YposGRP0
        cmp #COORD_Y_FIRST_LEVEL
        bmi checkFireButton ;se <0 è in fase di salto, altrimenti se =0 cade

        ;con questo controllo Harry non cade se non c'è collisione con PF
        lda BooleanHarrySuSecondoLivello
        bne checkFireButton

        ;se tutti le possibilità non ci sono, allora può cadere
        jmp preHarryStaFermo    ;se non è arrivato in fondo continua a cadere

; gestione salto se BooleanJump è diventato true
checkFireButton
        lda BooleanJump ;se true eseguo le operazioni per il salto
        bne .loadCoordJump ;se non lo è, esco

        sta JoystickPreviousDirection ;azzero la variabile altrimenti harry da fermo salta a sx o dx
        sta CursorTableCoordJump ;azzero
        lda #%10000000	; Fuoco?
	bit INPT4
        beq possibileFuocoSempre;se non è premuto salta ai controlli joy
azzeraFuocoSempre
        lda #0 ;tasto fuoco rilasciato, azzero la variabile
        sta BooleanFirePressed
        jmp Check_Joy0_Down

possibileFuocoSempre
        lda BooleanFirePressed ;verifico che il fuoco non sia sempre premuto
        bne Check_Joy0_Down;se lo è non salta e va al controllo direzionale joystick
        ;non era premuto sempre quindi è stato appena premuto
        ;metto a true la variabile
        lda #1
        sta BooleanFirePressed
        sta BooleanJump       ;pulsante fuoco premuto, esegue la checkFireButton al prossimo fotogramma
        ;attivo audio
        sta BooleanSuonoSalto
        jmp Check_Joy0_Down

.loadCoordJump
        lda CursorTableCoordJump
        cmp #17 ;a 17 ha finito di caricare i dati dalla tabella

        ; faccio 2 AND; Che sia a zero la lunghezza del salto - CursorTableCoordJump
        ; e che il pulsante del fuoco non sia perennemente premuto
        bne ProseguiSalto        ; se sono a zero, sono tornato a terra e riverifico pulsante
        lda #0
        sta BooleanJump
        ;lda #%10000000	; Fuoco? Ha finito il salto e FUOCO non deve essere considerato se mai rilasciato
	;bit INPT4
        ;beq Check_Joy0_Down; verifico la prima possibilità di input - no salto
        jmp Check_Joy0_Down;Controlla_Fuoco_Joy0  ; se è premuto salta per portare a false la variabile
ProseguiSalto
        ; in JoystickPreviousDirection ho memorizzato l'ultima direzione del Joystick
        ; verifico come se fosse realmente direzionato
        ; se sì da una parte o dall'altra incremento o decremento XposGRP0
        ; così prosegue il salto da solo.
        lda #%01000000	; Sinistra?
        cmp JoystickPreviousDirection
        bne try
        lda NrScreen
        beq .schermoZero  ; se è 0 allora controlla i limiti con la presenza del muro
        lda XposGRP0 ; altrimenti controlla i limiti senza il muro
        cmp #LEFT_LIMIT
        bne corriSXX ; se non è arrivato al limite viene animato
        dec NrScreen ; cambia schermo
        SPOSTA_SX_CURSORE_LINGOTTO_MACRO
        dec CursorNumScreen ;variabile per leggere che tipo di terreno visualizzare da WhichPF2
        lda #RIGHT_LIMIT ; carica coordinate limiti opposti
        sta XposGRP0 ; così da dare l'illusione che sta entrando dalla parte opposta
        jmp verifica
.schermoZero
        lda XposGRP0 ; carico posizione
        cmp #LEFT_LIMIT ; comparazione con coordinate limite muro
        beq verifica ; se è arrivato al limite consentito salta
corriSXX
        dec XposGRP0 ; altrimenti decrementa la variabile
        jmp verifica

try
        lda #%10000000          ;Destra?
        cmp JoystickPreviousDirection
        bne verifica
        lda NrScreen
        cmp #7          ;verifico se sono all'ultimo schermo
        beq .schermoSette ;se è 0 allora controlla i limiti con la presenza del muro
        lda XposGRP0
        cmp #RIGHT_LIMIT 
        bne corriDXX    ;se non è arrivato al limite viene animato
        inc NrScreen
        SPOSTA_DX_CURSORE_LINGOTTO_MACRO
        inc CursorNumScreen ;variabile per leggere che tipo di terreno visualizzare da WhichPF2
        lda #LEFT_LIMIT ;carica coordinate limiti opposti
        sta XposGRP0    ;così da dare l'illusione che sta entrando dalla parte opposta
        jmp verifica
.schermoSette
        lda XposGRP0    ;carico posizione
        cmp #RIGHT_LIMIT;comparazione con coordinate limite muro
        beq verifica    ;se è arrivato al limite viene animato ma non si muove - consentito salta
corriDXX
        inc XposGRP0    ;altrimenti si sposta a dx - incrementa la variabile

verifica
        ldy CursorTableCoordJump  ;prelevo dal vettore le coordinate del salto
        lda TableCoordJump,y
        clc
        adc YposGRP0
        sta YposGRP0            ;aggiorno le coordinate in Y
        inc CursorTableCoordJump
        lda #<FrameJump	; carico l'indirizzo del frame10
	sta PntrGRP0_low	; lo memorizzo nella cella che contiene l'indirizzo iniziale di Frame10
        jmp FineJoy0	; salto perchè altrimento anima il GRP0

Check_Joy0_Down
        lda #%00100000          ;Giù?
	bit SWCHA
        bne Check_Joy0_Up
        ;se joy è in giù && XposGRP0 è tra 75 e 84 && c'è la ladder, allora può scenderla, altrimenti cade
        lda XposGRP0
        cmp #75
        bmi Controlla_Joy0_Sx
        cmp #84
        bpl Controlla_Joy0_Sx
        lda BooleanLadder
        beq Controlla_Joy0_Sx
        ;fine dei se...
eScendiStaScala

        lda #COORD_Y_SECOND_LEVEL;verifico che non scenda di più del consentito
        cmp YposGRP0
        beq Controlla_Joy0_Sx   ;se arrivato in fondo allora esco, altrimenti si blocca al centro ladder
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        ;altrimenti se capita il salto, un fotogramma prima che scende la ladder, a fine ladder, salta!
        ;e adesso salta anche in fondo alla ladder se si tiene in joystick giù
        lda #0
        sta BooleanJump
        sta BooleanSuonoSalto
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        lda #79                 ;lo posiziono al centro della ladder
        sta XposGRP0            ;memorizzo nella coordinata X
        sta BooleanFaseScala    ;per evitare che salti sulla ladder - viene controllato all'inizio
        lda #<FrameClimbLadder	;carico l'indirizzo del frame dove sale la ladder
	sta PntrGRP0_low	;lo memorizzo nella cella che deve contenere il puntatore
        lda Offset              ;uso Offset per farlo muovere più lentamente quando scende la ladder e per rifletterlo
        sta REFP0               ;non è perfetto ma l'effetto stranamente è buono
        bne saltaAFineJoy
        inc YposGRP0            ;altrimenti decremento la coordinata Y
saltaAFineJoy
        jmp FineJoy0

Check_Joy0_Up
	lda #%00010000          ;Su?
	bit SWCHA
        bne Controlla_Joy0_Sx
        lda XposGRP0
        cmp #75
        bmi Controlla_Joy0_Sx
        cmp #84
        bpl Controlla_Joy0_Sx
        lda BooleanLadder
        beq Controlla_Joy0_Sx
eSaliStaScala
        lda #COORD_Y_FIRST_LEVEL ;verifico che non salga di più del consentito
        cmp YposGRP0
        beq Controlla_Joy0_Sx   ;se arrivato allora esco
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        ;altrimenti se capita il salto, un fotogramma prima che sale la ladder, a fine ladder, salta!
        ;e adesso salta anche in cima alla ladder se si tiene in joystick su
        lda #0
        sta BooleanJump
        sta BooleanSuonoSalto
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        lda #79                 ;lo posiziono al centro della ladder
        sta XposGRP0            ;memorizzo nella coordinata X
        sta BooleanFaseScala    ;per evitare che salti sulla ladder - viene controllato all'inizio
        lda #<FrameClimbLadder	;carico l'indirizzo del frame dove sale la ladder
	sta PntrGRP0_low	;lo memorizzo nella cella che deve contenere il puntatore
        lda Offset              ;uso Offset per farlo muovere più lentamente quando scende la ladder e per rifletterlo
        sta REFP0               ;non è perfetto ma l'effetto stranamente è buono
        bne saltaAFineJoy2
        dec YposGRP0            ;altrimenti decremento la coordinata Y
saltaAFineJoy2
        jmp FineJoy0

Controlla_Joy0_Sx
	lda #%01000000 ;Left?     
	bit SWCHA
        bne Controlla_Joy0_Dx
        sta JoystickPreviousDirection
        ;se su ladder non deve muoversi DX e SX
        lda YposGRP0
        cmp #COORD_Y_SECOND_LEVEL
        beq nonSuScala
        cmp #COORD_Y_FIRST_LEVEL
        beq nonSuScala
        jmp Controlla_Joy0_Dx
        ;fine se su ladder non deve muoversi DX e SX
nonSuScala
        lda #8                  ;carico valore per rifettere lo sprite
        sta REFP0               ;imposto riflesso sprite
        sta REFP0_ram
        ;limit screen
        lda NrScreen
        beq SchermoZero ;se è 0 allora controlla i limiti con la presenza del muro
        lda XposGRP0    ;altrimenti controlla i limiti senza il muro
        cmp #LEFT_LIMIT
        bne corriSX     ;se non è arrivato al limite viene animato
        dec NrScreen   ;cambia schermo
        SPOSTA_SX_CURSORE_LINGOTTO_MACRO
        dec CursorNumScreen ;variabile per leggere che tipo di terreno visualizzare da WhichPF2

        lda #RIGHT_LIMIT;carica coordinate limiti opposti
        sta XposGRP0    ;così da dare l'illusione che sta entrando dalla parte opposta
        jmp AnimaGRP0
SchermoZero
        lda XposGRP0    ;carico posizione
        cmp #LEFT_LIMIT ;comparazione con coordinate limite muro
        beq AnimaGRP0   ;se è arrivato al limite consentito salta
corriSX
        dec XposGRP0    ;altrimenti decrementa la variabile
        jmp AnimaGRP0
        ;limit screen

Controlla_Joy0_Dx
	lda #%10000000          ;Destra?
	bit SWCHA
        bne HarryStaFermo 	;se è arrivato qui, non c'è nessun movimento
        sta JoystickPreviousDirection
        ;se su ladder non deve muoversi DX e SX
        lda YposGRP0
        cmp #COORD_Y_SECOND_LEVEL
        beq nonSuScala2
        cmp #COORD_Y_FIRST_LEVEL
        beq nonSuScala2
        jmp HarryStaFermo
        ;fine se su ladder non deve muoversi DX e SX
nonSuScala2
        lda #0                  ;carico valore per rifettere lo sprite
        sta REFP0               ;imposto riflesso sprite
        sta REFP0_ram           ;lo salvo perchè viene alterato in macro punteggio
        ;limiti schermo
        lda NrScreen
        cmp #7          ;verifico se sono all'ultimo schermo
        beq SchermoSette;se è 0 allora controlla i limiti con la presenza del muro
        lda XposGRP0    ;altrimenti controlla i limiti  senza il muro
        cmp #RIGHT_LIMIT
        bne corriDX     ;se non è arrivato al limite viene animato
        inc NrScreen
        SPOSTA_DX_CURSORE_LINGOTTO_MACRO
        inc CursorNumScreen ;variabile per leggere che tipo di terreno visualizzare da WhichPF2

        lda #LEFT_LIMIT ;carica coordinate limiti opposti
        sta XposGRP0    ;così da dare l'illusione che sta entrando dalla parte opposta
        jmp AnimaGRP0
SchermoSette
        lda XposGRP0    ;carico posizione
        cmp #RIGHT_LIMIT;comparazione con coordinate limite muro
        beq AnimaGRP0   ;se è arrivato al limite viene animato ma non si muove - consentito salta
corriDX
        inc XposGRP0    ;altrimenti si sposta a dx - incrementa la variabile
        jmp AnimaGRP0

; harry cade
preHarryStaFermo
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        ;mi risolve problema che se non c'è collisione con PF nel fotogramma
        ;successivo all'inizio salto, cade ma il suono del salto viene riprodotto :(
        ;porto il cursore del suono alla fine così non riproduce mouse
        ;all'inizio del suono del salto ho messo il silenzio anche
        lda #18
        sta CursorSound0
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        lda #0
        sta BooleanJump
        inc YposGRP0 ;cade di 2 pixel per volta
        inc YposGRP0
        lda #1
        sta BooleanFirePressed ;mi evita che mentre cade se tengo premuto fuoco, poi salta
        sta BooleanFallpitFalls
        sta BooleanSoundFall
        jmp caricaPuntatoreFrame ; quando cade rimane col fotogramma di quando è fermo e non quando sale la ladder
;inizio HarryStaFermo
HarryStaFermo
        lda YposGRP0
        cmp #COORD_Y_SECOND_LEVEL
        beq caricaPuntatoreFrame
        cmp #COORD_Y_FIRST_LEVEL
        beq caricaPuntatoreFrame
        lda #<FrameClimbLadder	; carico l'indirizzo del frame dove sale la ladder
        jmp memorizzaFrame 
caricaPuntatoreFrame
        lda #0
        sta BooleanFaseScala
        lda #<Frame10	; carico l'indirizzo del frame10
memorizzaFrame
	sta PntrGRP0_low	; lo memorizzo nella cella che contiene l'indirizzo iniziale di Frame10	
        jmp FineJoy0	; salto perchè altrimenti anima il GRP0
;fine HarryStaFermo

AnimaGRP0
        lda #0
        sta BooleanFaseScala    ;;altrimenti se scendo ladder e corro giù+sx o dx, non salta

        inc IndFrqFtgrm ; inizio ciclo for - incremento indice frequenza nuovo fotogramma
        lda IndFrqFtgrm ; lo carico nell'accumulatore
        cmp #UPDATE_GRP0_EVERY_N_FRAME ; comparo con costante - 1 ogni 5 ScanLoop
        bne FineJoy0	; se non ha raggiunto 5, non anima grp0
        lda #0		    ; ha raggiunto 5, quindi azzero l'indice
        sta IndFrqFtgrm ; fine ciclo for - memorizzo l'indice azzerato

        ; vado ad aggiornare a quale fotogramma puntare
        lda #104	; carico il valore massimo del modulo - es 26*4=104
        sta Temp	; lo memorizzo - utilizzare una variabile temp
        lda QualFtgrPnt	; carico 0 la prima volta. Uso questa cella per l'indice grp0
        clc		; cancello il carry altrimenti ho un valore +1
        adc #26		; aggiungo il passo dell'indice - altezza fotogrammi quando grp0 corre
        cmp Temp	; verifico che non superi il massimo del modulo
        beq azzera	; se è zero salto ad azzerare la cella che contiene l'indice
	jmp end
azzera	
        lda #0

end
	sta QualFtgrPnt	; memorizzo l'indice grp0
        lda #<Frame0	; carico l'indirizzo del frame0 di partenza
        clc		        ; cancello il carry altrimenti ho valore +1
        adc QualFtgrPnt	; aggiungo l'offset da Frame0
        sta PntrGRP0_low	; aggiorno puntatore a nuovo fotogramma - forse posso levarla!!!!!
FineJoy0        
; fine gestione movimento joystick

        ENDM
