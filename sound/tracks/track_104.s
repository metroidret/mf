.align 2

.global track_104

track_104_0:
	.byte KEYSH, 0
	.byte TEMPO, 75
	.byte VOICE, 17
	.byte VOL, 55
	.byte PAN, c_v
	.byte N07, Cn3, v127
	.byte W07
	.byte FINE

.align 2

track_104:
	.byte 1
	.byte 0
	.byte 162
	.byte 0
	.word voicegroup017
	.word track_104_0

.align 2
