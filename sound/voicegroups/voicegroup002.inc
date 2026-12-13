	.align 2
	@********************** Voicegroup **********************@

	.global voicegroup002
voicegroup002:	@ 0x080a5b3c
	voice_keysplit_all voicegroup000, Cn1	@080a5b3c
	voice_square_1 0, 2, 2, 6, 13, 6	@080a5b48
	voice_directsound Cn3, 0, DirectSoundData_080B7054, 64, 188, 77, 242	@080a5b54
	voice_square_2 3, 0, 2, 5, 1	@080a5b60
	voice_directsound Cn3, 0, DirectSoundData_080B0E50, 255, 249, 77, 188	@080a5b6c
	voice_directsound Cn3, 0, DirectSoundData_080B3910, 37, 249, 180, 249	@080a5b78
	voice_directsound Cn3, 0, DirectSoundData_080B75BC, 255, 226, 77, 226	@080a5b84
	voice_keysplit_all voicegroup001, As1	@080a5b90
	voice_directsound_no_resample Cn3, 0, DirectSoundData_080B7A14, 255, 0, 255, 0	@080a5b9c
	voice_square_1 0, 2, 0, 0, 15, 0	@080a5ba8
	voice_directsound Cn3, 0, DirectSoundData_080B0310, 26, 252, 180, 242	@080a5bb4
	voice_directsound Cn3, 0, DirectSoundData_080B0310, 255, 0, 255, 0	@080a5bc0
	voice_directsound Cn3, 0, DirectSoundData_080B0310, 255, 226, 77, 242	@080a5bcc
