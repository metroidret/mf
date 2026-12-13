.align 2

.global track_715

track_715_0:
	.byte KEYSH, 0
	.byte TEMPO, 75
	.byte VOICE, 3
	.byte VOL, 120
	.byte N52, Cn3, v072
	.byte W52
	.byte VOICE, 1
	.byte N54, Cn3, v080
	.byte W08
	.byte W44
	.byte W03
	.byte VOICE, 0
	.byte TIE @ Cn3, v080
	.byte W13
	.byte W60
	.byte W60
	.byte W23
	.byte EOT @ Cn3, v080
	.byte FINE

.align 2

track_715:
	.byte 1
	.byte 0
	.byte 255
	.byte 128
	.word voicegroup036
	.word track_715_0

.align 2
