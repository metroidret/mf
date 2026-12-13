.align 2

.global track_230

track_230_0:
	.byte KEYSH, 0
	.byte TEMPO, 75
	.byte VOICE, 31
	.byte VOL, 55
	.byte PAN, c_v
	.byte BENDR, 12
	.byte PRIO, 1
	.byte BEND, c_v+46
	.byte N13, Cn3, v100
	.byte W16
	.byte FINE

track_230_1:
	.byte KEYSH, 0
	.byte VOICE, 19
	.byte VOL, 22
	.byte PAN, c_v
	.byte BENDR, 12
	.byte BEND, c_v+32
	.byte N13, Cn3, v100
	.byte W16
	.byte FINE

.align 2

track_230:
	.byte 2
	.byte 0
	.byte 197
	.byte 0
	.word voicegroup018
	.word track_230_0
	.word track_230_1

.align 2
