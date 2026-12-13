	.align 2
	@********************** Voicegroup **********************@

	.global voicegroup009
voicegroup009:	@ 0x080a5fbc
	voice_keysplit_all voicegroup000, Cn1	@080a5fbc
	voice_square_1 0, 2, 0, 0, 15, 0	@080a5fc8
	voice_directsound Cn3, 0, DirectSoundData_080D3694, 255, 0, 255, 0	@080a5fd4
	voice_directsound Cn3, 0, DirectSoundData_080D4204, 255, 0, 255, 216	@080a5fe0
	voice_directsound Cn3, 0, DirectSoundData_080D3694, 85, 195, 231, 195	@080a5fec
	voice_keysplit_all voicegroup008, 15	@080a5ff8
	voice_directsound Cn3, 0, DirectSoundData_080D468C, 255, 0, 255, 0	@080a6004
	voice_square_1_alt 0, 1, 0, 0, 15, 0	@080a6010
	voice_square_2_alt 0, 0, 0, 15, 0	@080a601c
	voice_directsound Cn3, 0, DirectSoundData_080D4CB4, 255, 0, 255, 0	@080a6028
	voice_square_1 0, 2, 0, 0, 15, 0	@080a6034
	voice_square_1 0, 2, 0, 0, 15, 0	@080a6040
	voice_square_1 0, 2, 0, 0, 15, 0	@080a604c
	voice_directsound Cn3, 0, DirectSoundData_080D5304, 64, 195, 77, 165	@080a6058
	voice_directsound_no_resample Cn3, 0, DirectSoundData_080D55D0, 255, 0, 255, 115	@080a6064
	voice_square_1 0, 2, 0, 0, 15, 0	@080a6070
	voice_directsound Cn3, 0, DirectSoundData_080D5A40, 255, 0, 255, 115	@080a607c
	voice_directsound Cn3, 0, DirectSoundData_080D5BB8, 255, 0, 255, 115	@080a6088
