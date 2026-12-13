.align 2

.global track_724

track_724_0:
	.byte KEYSH, 0
	.byte TEMPO, 75
	.byte VOICE, 15
	.byte VOL, 80
	.byte N48, Cn3, v080
	.byte W48
	.byte W02
	.byte VOICE, 22
	.byte N52 @ Cn3, v080
	.byte W10
	.byte W42
	.byte W01
	.byte VOICE, 23
	.byte TIE @ Cn3, v080
	.byte W17
	.byte W60
	.byte W60
	.byte W07
	.byte EOT @ Cn3, v080
	.byte FINE

.align 2

track_724:
	.byte 1
	.byte 0
	.byte 255
	.byte 128
	.word voicegroup036
	.word track_724_0

.align 2
