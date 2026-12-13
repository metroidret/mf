.align 2

.global track_709

track_709_0:
	.byte KEYSH, 0
	.byte TEMPO, 75
	.byte VOICE, 16
	.byte VOL, 80
	.byte N84, Cn3, v080
	.byte W60
	.byte W24
	.byte FINE

.align 2

track_709:
	.byte 1
	.byte 0
	.byte 255
	.byte 128
	.word voicegroup036
	.word track_709_0

.align 2
