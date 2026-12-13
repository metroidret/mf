.align 2

.global track_210

track_210_0:
	.byte KEYSH, 0
	.byte TEMPO, 75
	.byte VOICE, 1
	.byte VOL, 0
	.byte PAN, c_v
	.byte W08
	.byte VOL, 18
	.byte N36, Cn3, v127
	.byte W02
	.byte VOL, 21
	.byte W07
	.byte 23 @ VOL
	.byte W05
	.byte 24 @ VOL
	.byte W02
	.byte 25 @ VOL
	.byte W02
	.byte 27 @ VOL
	.byte W03
	.byte 29 @ VOL
	.byte W02
	.byte 31 @ VOL
	.byte W02
	.byte 33 @ VOL
	.byte W03
	.byte 38 @ VOL
	.byte W02
	.byte 42 @ VOL
	.byte W02
	.byte 50 @ VOL
	.byte W02
	.byte 59 @ VOL
	.byte W03
	.byte 72 @ VOL
	.byte W07
	.byte FINE

.align 2

track_210:
	.byte 1
	.byte 0
	.byte 170
	.byte 0
	.word voicegroup018
	.word track_210_0

.align 2
