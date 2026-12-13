.align 2

.global track_463

track_463_0:
	.byte KEYSH, 0
	.byte TEMPO, 75
	.byte VOICE, 97
	.byte VOL, 127
	.byte BENDR, 24
	.byte BEND, c_v
	.byte N18, Cn3, v100
	.byte W18
	.byte FINE

.align 2

track_463:
	.byte 1
	.byte 0
	.byte 165
	.byte 128
	.word voicegroup035
	.word track_463_0

.align 2
