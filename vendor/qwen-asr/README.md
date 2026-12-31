# qwen-asr, changed for Rumble-2-Flash

The C sources of https://github.com/antirez/qwen-asr at commit 924694251d9e0f18e5d86bbd06aa3ab5f870002d, MIT licence (see
`LICENSE`), without the command line program, the AVX kernels and the parts for GPUs. Blocks runs the speech model
Rumble-2-Flash of Reson8 with it, straight from the files Reson8 publishes at https://huggingface.co/Reson8/Rumble-2-Flash
(Apache 2.0). The model isn't in this repository or in the app.

What was changed, because Rumble-2-Flash is a smaller model of the same family:

- names of the weights (`model.audio_tower.`, `model.multi_modal_projector.`, `model.language_model.`)
- 14 layers in the decoder instead of 28, a vocabulary of 99630, and the numbers of its special tokens
- the start of the prompt, which asks for digits, no filler words, and the words as they were said
- `language` and `halt` in `qwen_ctx_t`, and a limit on the length of an answer that fits the length of the sound
