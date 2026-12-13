	.align 2
	@********************** Voicegroup **********************@

	.global voicegroup005
voicegroup005:	@ 0x080a5cf8
	voice_keysplit_all voicegroup000, Cn1	@080a5cf8
	voice_square_1_alt 0, 3, 0, 2, 4, 1	@080a5d04
	voice_directsound Cn3, 0, DirectSoundData_080C9BE4, 255, 226, 77, 242	@080a5d10
	voice_directsound Cn3, 0, DirectSoundData_080CA0BC, 255, 226, 77, 242	@080a5d1c
	voice_directsound Cn3, 0, DirectSoundData_080B83C0, 64, 0, 255, 0	@080a5d28
	voice_keysplit voicegroup005, (KeySplitTable_080a8c44 - Cn1)	@080a5d34
	voice_directsound Cn3, 0, DirectSoundData_080B0E50, 51, 0, 255, 0	@080a5d40
	voice_directsound Cn3, 0, DirectSoundData_080B8B88, 255, 0, 255, 0	@080a5d4c
	voice_directsound Cn3, 0, DirectSoundData_080B0E50, 51, 0, 255, 127	@080a5d58
	voice_directsound Cn3, 0, DirectSoundData_080CACAC, 10, 253, 77, 242	@080a5d64
	voice_directsound Cn3, 0, DirectSoundData_080CACAC, 37, 242, 255, 0	@080a5d70
	voice_square_1 0, 2, 0, 0, 15, 0	@080a5d7c
	voice_square_1_alt 0, 2, 2, 5, 15, 0	@080a5d88
