	.align 2
	@********************** Voicegroup **********************@

	.global voicegroup016
voicegroup016:	@ 0x080a6718
	voice_keysplit_all voicegroup000, Cn1	@080a6718
	voice_square_1_alt 0, 3, 0, 2, 4, 1	@080a6724
	voice_directsound Cn3, 0, DirectSoundData_080B0310, 255, 0, 255, 0	@080a6730
	voice_directsound Cn3, 0, DirectSoundData_080B8B88, 255, 0, 255, 0	@080a673c
	voice_directsound Cn3, 0, DirectSoundData_080B0E50, 255, 249, 77, 188	@080a6748
	voice_directsound Cn3, 0, DirectSoundData_080BA2C0, 64, 0, 255, 127	@080a6754
	voice_directsound Cn3, 0, DirectSoundData_080B0310, 26, 252, 180, 242	@080a6760
	voice_directsound Cn3, 0, DirectSoundData_080B3910, 37, 249, 180, 249	@080a676c
	voice_directsound Cn3, 0, DirectSoundData_080B8B88, 255, 242, 180, 242	@080a6778
	voice_directsound Cn3, 0, DirectSoundData_080B0E50, 255, 252, 154, 235	@080a6784
	voice_directsound Cn3, 0, DirectSoundData_080B0310, 37, 252, 180, 188	@080a6790
	voice_directsound Cn3, 0, DirectSoundData_080B0310, 64, 252, 180, 188	@080a679c
	voice_directsound Cn3, 0, DirectSoundData_080B8B88, 255, 226, 180, 226	@080a67a8
	voice_directsound Cn3, 0, DirectSoundData_080B0E50, 255, 216, 206, 216	@080a67b4
	voice_directsound Cn3, 0, DirectSoundData_080D2924, 255, 0, 255, 0	@080a67c0
	voice_directsound Cn3, 0, DirectSoundData_080D3598, 128, 0, 255, 216	@080a67cc
	voice_directsound Cn3, 0, DirectSoundData_080CACAC, 128, 0, 255, 216	@080a67d8
	voice_directsound Cn3, 0, DirectSoundData_080B0E50, 255, 249, 128, 249	@080a67e4
	voice_directsound Cn3, 0, DirectSoundData_080F4548, 255, 249, 25, 216	@080a67f0
	voice_directsound Cn3, 0, DirectSoundData_080BA964, 255, 0, 255, 0	@080a67fc
	voice_directsound Cn3, 0, DirectSoundData_080B8B88, 255, 0, 255, 216	@080a6808
	voice_square_1 0, 2, 0, 0, 15, 0	@080a6814
	voice_directsound_no_resample Cn3, 0, DirectSoundData_080F9A28, 255, 0, 255, 0	@080a6820
