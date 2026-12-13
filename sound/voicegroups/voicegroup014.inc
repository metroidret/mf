	.align 2
	@********************** Voicegroup **********************@

	.global voicegroup014
voicegroup014:	@ 0x080a6544
	voice_keysplit_all voicegroup000, Cn1	@080a6544
	voice_square_1 0, 2, 0, 0, 15, 0	@080a6550
	voice_square_1 0, 2, 0, 0, 15, 0	@080a655c
	voice_directsound Cn3, 0, DirectSoundData_080ACA18, 255, 250, 12, 235	@080a6568
	voice_square_1 0, 2, 0, 0, 15, 0	@080a6574
	voice_square_1 0, 2, 0, 0, 15, 0	@080a6580
	voice_directsound Cn3, 0, DirectSoundData_080F5F80, 255, 226, 77, 226	@080a658c
	voice_square_1 0, 2, 0, 0, 15, 0	@080a6598
	voice_square_1 0, 2, 0, 0, 15, 0	@080a65a4
	voice_directsound Cn3, 0, DirectSoundData_080F6FF0, 255, 195, 77, 249	@080a65b0
	voice_directsound Cn3, 0, DirectSoundData_080B3910, 255, 195, 77, 216	@080a65bc
	voice_directsound Cn3, 0, DirectSoundData_080B8B88, 255, 0, 255, 0	@080a65c8
	voice_directsound Cn3, 0, DirectSoundData_080B8B88, 64, 127, 255, 165	@080a65d4
	voice_square_1_alt 0, 3, 0, 6, 7, 6	@080a65e0
	voice_square_1 0, 2, 0, 0, 15, 0	@080a65ec
	voice_square_1 0, 2, 0, 0, 15, 0	@080a65f8
	voice_square_1 0, 2, 0, 0, 15, 0	@080a6604
	voice_directsound Cn3, 0, DirectSoundData_080DABEC, 255, 0, 255, 0	@080a6610
	voice_directsound Cn3, 0, DirectSoundData_080D8528, 255, 0, 255, 0	@080a661c
