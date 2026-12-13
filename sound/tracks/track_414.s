.align 2

.global track_414

track_414_0:
	.byte KEYSH, 0
	.byte TEMPO, 75
	.byte VOICE, 65
	.byte VOL, 0
	.byte PAN, c_v
	.byte N36, Cn2, v080
	.byte W01
	.byte VOL, 1
	.byte W01
	.byte 2 @ VOL
	.byte W01
	.byte 3 @ VOL
	.byte W01
	.byte 5 @ VOL
	.byte W01
	.byte 6 @ VOL
	.byte W01
	.byte 7 @ VOL
	.byte W01
	.byte 8 @ VOL
	.byte W01
	.byte 10 @ VOL
	.byte W01
	.byte 11 @ VOL
	.byte W01
	.byte 12 @ VOL
	.byte W01
	.byte 13 @ VOL
	.byte W01
	.byte 15 @ VOL
	.byte W01
	.byte 16 @ VOL
	.byte W01
	.byte 17 @ VOL
	.byte W01
	.byte 18 @ VOL
	.byte W01
	.byte 20 @ VOL
	.byte W01
	.byte 21 @ VOL
	.byte W01
	.byte 22 @ VOL
	.byte W01
	.byte 23 @ VOL
	.byte W01
	.byte 25 @ VOL
	.byte W04
	.byte 25 @ VOL
	.byte W01
	.byte 24 @ VOL
	.byte W01
	.byte 23 @ VOL
	.byte W01
	.byte 22 @ VOL
	.byte W01
	.byte 21 @ VOL
	.byte W01
	.byte 19 @ VOL
	.byte W01
	.byte 17 @ VOL
	.byte W01
	.byte 15 @ VOL
	.byte W01
	.byte 12 @ VOL
	.byte W01
	.byte 9 @ VOL
	.byte W01
	.byte 4 @ VOL
	.byte W01
	.byte 0 @ VOL
	.byte W01
	.byte FINE

.align 2

track_414:
	.byte 1
	.byte 0
	.byte 162
	.byte 0
	.word voicegroup019
	.word track_414_0

.align 2
