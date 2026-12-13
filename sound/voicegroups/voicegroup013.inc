	.align 2
	@********************** Voicegroup **********************@

	.global voicegroup013
voicegroup013:	@ 0x080a64c0
	voice_keysplit_all voicegroup000, Cn1	@080a64c0
	voice_square_2_alt 3, 0, 0, 15, 0	@080a64cc
	voice_directsound Cn3, 0, DirectSoundData_080D468C, 255, 0, 255, 216	@080a64d8
	voice_directsound Cn3, 0, DirectSoundData_080B8B88, 255, 0, 255, 216	@080a64e4
	voice_square_1 0, 0, 0, 2, 7, 2	@080a64f0
	voice_directsound Cn3, 0, DirectSoundData_080BA964, 255, 0, 255, 0	@080a64fc
	voice_directsound Cn3, 0, DirectSoundData_080B0E50, 255, 249, 77, 188	@080a6508
	voice_directsound Cn3, 0, DirectSoundData_080B0E50, 255, 249, 128, 249	@080a6514
	voice_directsound Cn3, 0, DirectSoundData_080D3598, 255, 242, 77, 249	@080a6520
	voice_directsound Cn3, 0, DirectSoundData_080F4548, 255, 249, 25, 216	@080a652c
	voice_directsound Cn3, 0, DirectSoundData_080BDB48, 15, 254, 123, 218	@080a6538
