	.align 2
	@********************** Voicegroup **********************@

	.global voicegroup031
voicegroup031:	@ 0x080a81e8
	voice_directsound Cn3, 0, DirectSoundData_08128D40, 255, 0, 255, 0	@080a81e8
	voice_directsound Cn3, 0, DirectSoundData_08140CC8, 13, 0, 255, 0	@080a81f4
	voice_directsound Cn3, 0, DirectSoundData_08180460, 255, 0, 255, 0	@080a8200
	voice_directsound_reverse Cn3, 0, DirectSoundData_08180460, 255, 0, 255, 0	@080a820c
	voice_directsound Cn3, 0, DirectSoundData_08188BD0, 255, 0, 255, 0	@080a8218
	voice_directsound Cn3, 0, DirectSoundData_08140728, 255, 0, 255, 0	@080a8224
	voice_directsound Cn3, 0, DirectSoundData_0812E970, 255, 0, 255, 0	@080a8230
	voice_directsound Cn3, 0, DirectSoundData_08125B24, 255, 0, 255, 0	@080a823c
	voice_directsound Cn3, 0, DirectSoundData_08157BF8, 255, 0, 218, 0	@080a8248
	voice_directsound Cn3, 0, DirectSoundData_08130750, 255, 0, 255, 0	@080a8254
	voice_noise 60, 0, 0, 0, 1, 0, 13, 5	@080a8260
