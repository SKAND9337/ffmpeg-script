# Syntax
### **ffmpeg** *[globalOptions]* {*[inputFileOptions]* **-i input_path.format**} ... {*[outputFileOptions]* **output_name.format**}
Everything boldened is necessary, italic is optional.

# Streamcopy and `-c` Flag
'Stream' refers to input or output provided by user. Typical video input will usually have two streams (audio and video).

No encoding, decoding, editing the input and directly giving the output is called streamcopy.

`ffmpeg -i <input.format> -c copy <output.format>`

- `-c` flag selects the codec, `copy` encoder is streamcopy with no transcoding.
`c:a` selects audio stream codec > `c:a aac` selects aac codec for audio transcoding.

- `c:v` selects video stream codec > `c:v libx264/5` selects H.265/H.265 codec for video transcoding.

- `c:s` selects subtitle stream codec

# Transcoding and `map`
The process of decoding a stream (input) and re-encoding (to output). Is lossy/degrade input quality. 

Only transcode when something has to change, for example:
- File format
- Quality or Bitrate
- Resampling or Deinterlacing
etc.

`-map` flag... *maps*/connects, one input stream to other (output's). To refer to inputs/outputs in options, you must use their indices. For example, the first input is 0, the second is 1, etc. 

Similarly, streams within an input/output are referred to by their indices. For example, 2:3 refers to the fourth stream in the third input or output.

## Special case: Stripping away of streams from output
`-vn`, `-an`, `-sn` will exclude the video, audio and subtitle streams from output respectively.

---

`ffmpeg -i INPUT.mkv -map 0:v -map 0:a -c:v libx264 -c:a copy OUTPUT.mp4`

Input: "INPUT.mkv"

Mappings: 
- input 0's video, used `:v` to select the video stream
- input 0's audio, used `:a` to select the audio stream

Codecs:
- Input's video stream transcoded to H.264, used `-c:v libx264`
- Input's audio stream was streamcopied, used `-c:a copy`

Output: "OUTPUT.mp4"

# CRF flag
Compression rate factor. Higher the number, more the size compression, worse the quality.

`ffmpeg -i <inputPath> -crf X <outputPath>`

For H.264:
- 23: Excellent Quality, standard size
- 17-19: Virtually lossless, large size
- 28: Minor losses, suitable for mobile and emails
- 33: Noticeable artifacts, small size tho
- 0: Mathematically lossless, only for professionals

For H.265:
- 28: Standard for H.265 (~23 H.264)
- 22-23: Virtually lossless (~18 H.264)
- 33-35: Significant compression
- 0: don't.

# Filtergraphs (Editing)
`-filter:v` or `-vf` for video streams, and `-filter:a` or `-af` for audio streams 

Run `ffmpeg -filters` in terminal to see all filters.

# Stream specifier and `-b`
A stream specifier is a string generally appended to the option name and separated from it by a colon.

`-codec:a:0 ac3` will select 1st audio stream from input and convert to ac3 for output.
`-codec:v:1 libx265` will select 2nd video stream from input and transcode to H.265 for output.

`-b` flag can select all streams for video/audio/subtitle.

# Extra flags
- `-y`: no more need to press y before output.
- `-n`: no overwriting output files, and exit immediately if a specified output file already exists.
- `-t X`: output file will be X seconds long; use before `-i`.
- `-metadata <head>=<data>`: includes specified metadata.
- `-r X`: output file is limited to X FPS.
- `-vf "scale=W:H"`: allows custom resolution.
- `-aspect W:H`: sets width:height aspect ratio; even W/H floats work.
- `-display_rotation`: sets rotation value of INPUT video; float specifying the amount in degree by which the video should be rotated anti-clockwise. USE BEFORE `-i`.
- `-vf rotate=X`: sets rotation value of output video, in radians.
- `-display_hflip`: horizontal flip the output video.
- `-display_vflip`: horizontal flip the output video.
- `-ar`: sets audio sampling frequency. 
- `-aq`: sets audio quality.

# `ffprobe` command
`ffprobe <video_path>` lets you view metadata quickly.