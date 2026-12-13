	.align 2
	@********************** Voicegroup **********************@

	.global voicegroup033
voicegroup033:	@ 0x080a82f0
	voice_directsound Cn3, 0, DirectSoundData_08128D40, 255, 0, 255, 0	@080a82f0
	voice_directsound Cn3, 0, DirectSoundData_08157BF8, 255, 0, 218, 0	@080a82fc
	voice_directsound Cn3, 0, DirectSoundData_08130750, 255, 0, 255, 0	@080a8308
	voice_noise 60, 0, 0, 0, 1, 0, 13, 5	@080a8314
	voice_noise 60, 0, 0, 0, 0, 0, 13, 5	@080a8320
	voice_directsound Cn3, 0, DirectSoundData_08140728, 255, 0, 255, 0	@080a832c
	voice_directsound Cn3, 0, DirectSoundData_0811CBA8, 255, 0, 255, 0	@080a8338
	voice_directsound_reverse Cn3, 0, DirectSoundData_08130750, 255, 0, 255, 0	@080a8344
	voice_directsound_no_resample Cn3, 0, DirectSoundData_0811A6B8, 255, 0, 180, 0	@080a8350
	voice_noise 60, 0, 0, 0, 0, 0, 10, 6	@080a835c
	voice_directsound Cn3, 0, DirectSoundData_0818C930, 255, 0, 255, 0	@080a8368
	voice_directsound Cn3, 0, DirectSoundData_08186F98, 255, 0, 255, 0	@080a8374
	voice_directsound Cn3, 0, DirectSoundData_08145230, 255, 0, 255, 0	@080a8380
