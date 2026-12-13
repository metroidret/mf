	.align 2
	@********************** Voicegroup **********************@

	.global voicegroup007
voicegroup007:	@ 0x080a5e3c
	voice_keysplit_all voicegroup000, Cn1	@080a5e3c
	voice_keysplit_all voicegroup004, 6	@080a5e48
	voice_square_1_alt 0, 0, 0, 6, 1, 7	@080a5e54
	voice_square_1_alt 0, 1, 0, 0, 15, 0	@080a5e60
	voice_directsound_no_resample Cn3, 0, DirectSoundData_080CCD9C, 255, 0, 255, 0	@080a5e6c
	voice_directsound Cn3, 0, DirectSoundData_080CEE3C, 19, 249, 25, 249	@080a5e78
	voice_directsound Cn3, 0, DirectSoundData_080CEE3C, 255, 226, 77, 242	@080a5e84
	voice_square_1 0, 2, 0, 0, 15, 0	@080a5e90
	voice_square_2_alt 2, 0, 2, 4, 1	@080a5e9c
	voice_square_1 0, 0, 0, 2, 4, 1	@080a5ea8
	voice_directsound Cn3, 0, DirectSoundData_080CF140, 255, 0, 255, 0	@080a5eb4
	voice_directsound Cn3, 0, DirectSoundData_080BBB78, 255, 0, 255, 249	@080a5ec0
	voice_directsound Cn3, 0, DirectSoundData_080CF140, 255, 235, 77, 235	@080a5ecc
	voice_square_1 0, 2, 0, 0, 15, 0	@080a5ed8
	voice_square_1 0, 2, 0, 0, 15, 0	@080a5ee4
	voice_directsound Cn3, 0, DirectSoundData_080B0310, 255, 226, 77, 242	@080a5ef0
	voice_directsound Cn3, 0, DirectSoundData_080B0310, 255, 0, 255, 0	@080a5efc
	voice_directsound Cn3, 0, DirectSoundData_080B0E50, 255, 0, 255, 0	@080a5f08
	voice_directsound Cn3, 0, DirectSoundData_080B0E50, 255, 195, 77, 165	@080a5f14
	voice_directsound Cn3, 0, DirectSoundData_080B8B88, 255, 0, 255, 0	@080a5f20
	voice_directsound_no_resample Cn3, 0, DirectSoundData_080D05B8, 255, 0, 255, 0	@080a5f2c
	voice_directsound_no_resample Cn3, 0, DirectSoundData_080D0BF4, 255, 0, 255, 0	@080a5f38
	voice_square_1 0, 2, 0, 0, 15, 0	@080a5f44
	voice_directsound_no_resample Cn3, 0, DirectSoundData_080D1414, 255, 0, 255, 0	@080a5f50
	voice_directsound_no_resample Cn3, 0, DirectSoundData_080D1CB4, 255, 0, 255, 0	@080a5f5c
