	.align 2
	@********************** Voicegroup **********************@

	.global voicegroup001
voicegroup001:	@ 0x080a59e0
	voice_keysplit_all voicegroup000, Cn1	@080a59e0
	voice_directsound Cn3, 0, DirectSoundData_080AFED0, 255, 188, 0, 188	@080a59ec
	voice_directsound Cn3, 0, DirectSoundData_080B0310, 255, 226, 77, 242	@080a59f8
	voice_directsound Cn3, 0, DirectSoundData_080B0E50, 255, 226, 77, 242	@080a5a04
	voice_directsound Cn3, 0, DirectSoundData_080B3148, 255, 249, 128, 242	@080a5a10
	voice_square_1_alt 0, 3, 0, 4, 4, 4	@080a5a1c
	voice_square_2_alt 2, 0, 4, 4, 4	@080a5a28
	voice_square_1_alt 0, 3, 0, 2, 4, 1	@080a5a34
	voice_square_1_alt 0, 3, 0, 0, 15, 0	@080a5a40
	voice_square_2 0, 0, 6, 6, 6	@080a5a4c
	voice_directsound Cn3, 0, DirectSoundData_080B3910, 37, 249, 180, 249	@080a5a58
	voice_directsound Cn3, 0, DirectSoundData_080B3910, 255, 195, 154, 165	@080a5a64
	voice_directsound Cn3, 0, DirectSoundData_080B4520, 255, 195, 77, 165	@080a5a70
	voice_square_1 0, 3, 0, 6, 6, 6	@080a5a7c
	voice_directsound_no_resample Cn3, 0, DirectSoundData_080B51D0, 255, 226, 77, 226	@080a5a88
	voice_directsound_no_resample Cn3, 0, DirectSoundData_080B5750, 255, 226, 77, 226	@080a5a94
	voice_square_1 0, 2, 0, 0, 15, 0	@080a5aa0
	voice_square_1 0, 2, 0, 0, 15, 0	@080a5aac
	voice_square_1 0, 2, 0, 0, 15, 0	@080a5ab8
	voice_square_1 0, 2, 0, 0, 15, 0	@080a5ac4
	voice_square_1 0, 2, 0, 0, 15, 0	@080a5ad0
	voice_directsound_no_resample Cn3, 0, DirectSoundData_080B5BC8, 255, 226, 77, 226	@080a5adc
	voice_square_1 0, 2, 0, 0, 15, 0	@080a5ae8
	voice_square_1 0, 2, 0, 0, 15, 0	@080a5af4
	voice_directsound_no_resample Cn3, 0, DirectSoundData_080B60A4, 255, 226, 77, 226	@080a5b00
	voice_square_1 0, 2, 0, 0, 15, 0	@080a5b0c
	voice_square_1 0, 2, 0, 0, 15, 0	@080a5b18
	voice_square_1 0, 2, 0, 0, 15, 0	@080a5b24
	voice_directsound_no_resample Cn3, 0, DirectSoundData_080B6A84, 255, 226, 77, 226	@080a5b30
