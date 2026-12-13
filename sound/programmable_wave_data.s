.section .rodata

    .global wave000_triangle  @ unused (no references in ROM)
wave000_triangle: @ 080a8c8c
    .incbin "sound/programmable_wave_samples/wave000_triangle.pcm"

    .global wave001_triangle  @ unused (no references in ROM)
wave001_triangle: @ 080a8c9c
    .incbin "sound/programmable_wave_samples/wave001_triangle.pcm"

    .global wave002_saw
wave002_saw: @ 080a8cac
    .incbin "sound/programmable_wave_samples/wave002_saw.pcm"

    .global wave003_square50
wave003_square50: @ 080a8cbc
    .incbin "sound/programmable_wave_samples/wave003_square50.pcm"

    .global wave004_triangle
wave004_triangle: @ 080a8ccc
    .incbin "sound/programmable_wave_samples/wave004_triangle.pcm"

