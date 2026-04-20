#pragma once
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
extern "C"{
  #include <libavcodec/avcodec.h>
  #include <libavformat/avformat.h>
  #include <inttypes.h>
  #include <libswscale/swscale.h>
  #include <libswresample/swresample.h>
}

struct VideoReaderState{

  int width, height;
  uint8_t frame_buffer;
  
  AVRational time_base;
  AVCodec * av_codec;
  AVFormatContext* av_format_ctx;
  AVCodecContext* av_codec_ctx;
  int video_stream_index;
  int audio_stream_index;
  AVFrame* av_frame;
  AVPacket * av_packet;
  SwsContext* sws_scaler_ctx = nullptr;
};

bool video_reader_open(VideoReaderState* state, const char* filename);

bool video_reader_read_frame(VideoReaderState* state, uint8_t* frame_buffer, int64_t* pts);

bool video_reader_close(VideoReaderState* state);

int decode_audio(VideoReaderState* state, const char * filename);
int decode_audio2(VideoReaderState* state, const char * filename);

void audio_pack_stream(AVCodecContext* codec_ctx, AVFrame *frame, uint8_t *dst, int *size);
