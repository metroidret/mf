	.align 2
	@********************** Voicegroup **********************@

	.global voicegroup004
voicegroup004:	@ 0x080a5ca4
	voice_keysplit_all voicegroup000, Cn1	@080a5ca4
	voice_square_1_alt 0, 2, 0, 3, 9, 5	@080a5cb0
	voice_directsound Cn3, 0, DirectSoundData_080BE5B8, 8, 0, 255, 0	@080a5cbc
	voice_directsound Cn3, 0, DirectSoundData_080BF78C, 8, 0, 255, 0	@080a5cc8
	voice_directsound Cn3, 0, DirectSoundData_080C857C, 8, 242, 51, 253	@080a5cd4
	voice_directsound Cn3, 0, DirectSoundData_080B75BC, 255, 226, 77, 226	@080a5ce0
	voice_directsound Cn3, 0, DirectSoundData_080C9288, 255, 226, 77, 242	@080a5cec
