	.align 2
	@********************** Voicegroup **********************@

	.global voicegroup006
voicegroup006:	@ 0x080a5d94
	voice_keysplit_all voicegroup000, Cn1	@080a5d94
	voice_square_1_alt 0, 3, 0, 6, 3, 1	@080a5da0
	voice_directsound Cn3, 0, DirectSoundData_080B0310, 255, 0, 255, 0	@080a5dac
	voice_directsound Cn3, 0, DirectSoundData_080B0E50, 255, 226, 77, 242	@080a5db8
	voice_directsound Cn3, 0, DirectSoundData_080B0E50, 255, 249, 77, 188	@080a5dc4
	voice_directsound Cn3, 0, DirectSoundData_080B8B88, 255, 0, 255, 0	@080a5dd0
	voice_square_1 0, 2, 0, 0, 15, 0	@080a5ddc
	voice_square_1 0, 2, 0, 0, 15, 0	@080a5de8
	voice_directsound Cn3, 0, DirectSoundData_080ABA4C, 255, 232, 85, 232	@080a5df4
	voice_square_1_alt 0, 3, 6, 6, 5, 6	@080a5e00
	voice_square_1_alt 0, 3, 5, 6, 5, 6	@080a5e0c
	voice_directsound Cn3, 0, DirectSoundData_080B6A84, 255, 226, 77, 226	@080a5e18
	voice_directsound Gn2, 0, DirectSoundData_080AA84C, 255, 0, 255, 0	@080a5e24
	voice_directsound Dn4, 0, DirectSoundData_080AE354, 255, 195, 77, 165	@080a5e30
