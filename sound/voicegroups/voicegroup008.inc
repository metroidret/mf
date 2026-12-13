	.align 2
	@********************** Voicegroup **********************@

	.global voicegroup008
voicegroup008:	@ 0x080a5f68
	voice_directsound Cn3, 0, DirectSoundData_080D1F1C, 255, 0, 255, 0	@080a5f68
	voice_square_1 0, 2, 0, 0, 15, 0	@080a5f74
	voice_directsound Cn3, 0, DirectSoundData_080D2924, 255, 0, 255, 0	@080a5f80
	voice_directsound Cn3, 0, DirectSoundData_080D3598, 128, 0, 255, 165	@080a5f8c
	voice_directsound Cn3, 0, DirectSoundData_080D3598, 128, 0, 255, 188	@080a5f98
	voice_square_1_alt 0, 2, 0, 0, 15, 0	@080a5fa4
	voice_square_2_alt 2, 0, 0, 15, 0	@080a5fb0
