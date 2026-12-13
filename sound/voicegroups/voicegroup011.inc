	.align 2
	@********************** Voicegroup **********************@

	.global voicegroup011
voicegroup011:	@ 0x080a61fc
	voice_keysplit_all voicegroup000, Cn1	@080a61fc
	voice_square_1 0, 0, 0, 0, 15, 0	@080a6208
	voice_directsound Cn3, 0, DirectSoundData_080E6FBC, 255, 0, 255, 0	@080a6214
	voice_directsound Cn3, 0, DirectSoundData_080E7880, 255, 0, 255, 0	@080a6220
	voice_directsound Cn3, 0, DirectSoundData_080EBEFC, 255, 0, 255, 0	@080a622c
	voice_directsound Cn3, 0, DirectSoundData_080E84E8, 255, 253, 128, 249	@080a6238
	voice_directsound Cn3, 0, DirectSoundData_080E84E8, 8, 253, 128, 249	@080a6244
	voice_keysplit_all voicegroup008, 8	@080a6250
	voice_square_1 0, 2, 0, 0, 15, 0	@080a625c
	voice_directsound Cn3, 0, DirectSoundData_080EA434, 255, 0, 255, 0	@080a6268
	voice_square_1 0, 2, 0, 0, 15, 0	@080a6274
	voice_directsound Cn3, 0, DirectSoundData_080B3910, 255, 195, 77, 165	@080a6280
	voice_directsound Cn3, 0, DirectSoundData_080ED67C, 128, 0, 255, 127	@080a628c
	voice_square_1 0, 2, 0, 0, 15, 0	@080a6298
	voice_square_1 0, 2, 0, 0, 15, 0	@080a62a4
	voice_square_1 0, 2, 0, 0, 15, 0	@080a62b0
	voice_directsound Cn3, 0, DirectSoundData_080B0E50, 255, 249, 77, 188	@080a62bc
	voice_directsound Cn3, 0, DirectSoundData_080EA74C, 255, 0, 255, 0	@080a62c8
	voice_directsound Cn3, 0, DirectSoundData_080EADF4, 255, 0, 255, 0	@080a62d4
	voice_directsound Cn3, 0, DirectSoundData_080B0E50, 51, 0, 255, 0	@080a62e0
	voice_directsound Cn3, 0, DirectSoundData_080BDB48, 15, 254, 123, 218	@080a62ec
