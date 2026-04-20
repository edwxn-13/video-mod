#include "video_reader.hpp"



bool video_reader_open(VideoReaderState* state, const char* filename)
{
  auto& width = state->width;
  auto& height = state->height;
  auto& time_base = state->time_base;
  auto& av_format_ctx = state->av_format_ctx;
  auto& av_codec_ctx = state->av_codec_ctx;
  auto& video_stream_index = state->video_stream_index;
  auto& audio_stream_index = state->audio_stream_index;
  auto& av_frame = state->av_frame;
  auto& av_packet = state->av_packet;
  
  //Open file using libavformat
  av_format_ctx = avformat_alloc_context();
  if(!av_format_ctx)
  {
    printf("rip no av format ctx");
    return false;
  }
  
  if(avformat_open_input(&av_format_ctx, filename, NULL, NULL) != 0)
  {
    printf("couldn't open video file");
    return false;
  }
  
  //find the first valid video stream within the file
  video_stream_index = -1;
  AVCodecParameters* av_codec_params;
  const AVCodec* av_codec;
  for(int i = 0; i < av_format_ctx->nb_streams; ++i)
  {
    av_codec_params = av_format_ctx->streams[i]->codecpar;
    av_codec = avcodec_find_decoder(av_codec_params->codec_id);
    
    if(!av_codec)
    {
      continue;
    }
    
    if(av_codec_params->codec_type == AVMEDIA_TYPE_VIDEO)
    {
      width = av_codec_params->width;
      height = av_codec_params->height;
      video_stream_index = i;
      time_base = av_format_ctx->streams[i]->time_base;
      break;
    }
    
    
    int j = 1;
    
  }
  
  if(video_stream_index == -1)
  {
    printf("couldn't find video stream file\n");
    return false;
  }
  
  //setup codec context for the decoder
  av_codec_ctx = avcodec_alloc_context3(av_codec);
  if(!av_codec_ctx)
  {
    printf("couldn't create avcodeccontext \n");
    return false;
  }
  
  if(avcodec_parameters_to_context(av_codec_ctx, av_codec_params) < 0)
  {
    printf("couldn't init avcodec context");
  }
  
  if(avcodec_open2(av_codec_ctx, av_codec, NULL)< 0)
  {
    printf("couldn't open codec");
    return false;
  }
  
  av_frame = av_frame_alloc();
  if(!av_frame){printf("failed to alloc avframe\n"); return false;}
  av_packet = av_packet_alloc();
  if(!av_packet){printf("failed to alloc avpacket\n"); return false;}

  
  return true;
}

bool video_reader_read_frame(VideoReaderState* state, uint8_t* frame_buffer, int64_t* pts)
{
  auto& width = state->width;
  auto& height = state->height;
  auto& av_format_ctx = state->av_format_ctx;
  auto& av_codec_ctx = state->av_codec_ctx;
  auto& video_stream_index = state->video_stream_index;
  auto& av_frame = state->av_frame;
  auto& av_packet = state->av_packet;
  auto& sws_scaler_ctx = state->sws_scaler_ctx;

  int response;
  if(av_read_frame(av_format_ctx, av_packet) < 0)
  {
    printf("finished/n");
  }
  while(av_read_frame(av_format_ctx, av_packet) >= 0){
    if(av_packet->stream_index != video_stream_index)
    {
      av_packet_unref(av_packet);
      
      continue;
    }
   response = avcodec_send_packet(av_codec_ctx, av_packet);
    if(response < 0){ printf("failed to decode packet: %s\n", av_err2str(response)); return false;}
    response = avcodec_receive_frame(av_codec_ctx, av_frame);
    if(response == AVERROR(EAGAIN) || response == AVERROR_EOF)
    {
      av_packet_unref(av_packet);
      continue;
    } else if (response < 0){
      printf("error : failed to decode packet : %s\n", av_err2str(response));
    }
    
    av_packet_unref(av_packet);

    break;
  }
  
  *pts = av_frame->pts;
  
  if(!sws_scaler_ctx){
    sws_scaler_ctx = sws_getContext(width, height, av_codec_ctx->pix_fmt,
                                    width, height, AV_PIX_FMT_RGB0,
                                    SWS_BICUBIC, NULL, NULL, NULL);
  }
  if(!sws_scaler_ctx)
  {
    printf("no scaler ctx");
    return false;
  }
    
  u_int8_t* dest[4] = {frame_buffer, NULL, NULL, NULL};
  int dest_linesize[4] = {width * 4, 0, 0, 0};
  sws_scale(sws_scaler_ctx, av_frame->data, av_frame->linesize, 0, av_frame->height, dest, dest_linesize);

  
  return true;
}

bool video_reader_close(VideoReaderState* state)
{
  sws_freeContext(state->sws_scaler_ctx);
  avformat_close_input(&state->av_format_ctx);
  avformat_free_context(state->av_format_ctx);
  av_frame_free(&state->av_frame);
  av_packet_free(&state->av_packet);
  avcodec_free_context(&state->av_codec_ctx);
}


int decode_audio(VideoReaderState* state, const char * filename)
{
  
  auto& width = state->width;
  auto& height = state->height;
  auto& time_base = state->time_base;
  auto& av_format_ctx = state->av_format_ctx;
  auto& av_codec_ctx = state->av_codec_ctx;
  auto& video_stream_index = state->video_stream_index;
  auto& audio_stream_index = state->audio_stream_index;
  auto& av_frame = state->av_frame;
  auto& av_packet = state->av_packet;
  
  SwrContext *swr_ctx = NULL;
  AVSampleFormat src_sample_fmt, dst_sample_fmt;
  AVChannelLayout *src_ch_layout, *dst_ch_layout;
  uint8_t **buf = NULL;
  int dst_nb_samples = 0, max_dst_nb_samples = 0;
  int src_rate = 0, dst_rate = 0;
  int src_nb_channels = 0, dst_nb_channels = 0;
  int dst_linesize = 0;

  //Open file using libavformat
  av_format_ctx = avformat_alloc_context();
  if(!av_format_ctx)
  {
    printf("rip no av format ctx");
    return false;
  }
  
  if(avformat_open_input(&av_format_ctx, filename, NULL, NULL) != 0)
  {
    printf("couldn't open video file");
    return false;
  }
  
  //find the first valid video stream within the file
  audio_stream_index = -1;
  AVCodecParameters* av_codec_params;
  const AVCodec* av_codec;
  for(int i = 0; i < av_format_ctx->nb_streams; ++i)
  {
    av_codec_params = av_format_ctx->streams[i]->codecpar;
    av_codec = avcodec_find_decoder(av_codec_params->codec_id);
    
    if(!av_codec)
    {
      continue;
    }
    
    if(av_codec_params->codec_type == AVMEDIA_TYPE_AUDIO)
    {
      audio_stream_index = i;
      break;
    }
  }
  
  if(video_stream_index == -1)
  {
    printf("couldn't find video stream file\n");
    return 1;
  }
  
  //setup codec context for the decoder
  av_codec_ctx = avcodec_alloc_context3(av_codec);
  if(!av_codec_ctx)
  {
    printf("couldn't create avcodeccontext \n");
    return 1;
  }
  
  if(avcodec_parameters_to_context(av_codec_ctx, av_codec_params) < 0)
  {
    printf("couldn't init avcodec context");
  }
  
  if(avcodec_open2(av_codec_ctx, av_codec, NULL)< 0)
  {
    printf("couldn't open codec");
    return 1;
  }
  
  av_frame = av_frame_alloc();
  if(!av_frame){printf("failed to alloc avframe\n"); return false;}
  av_packet = av_packet_alloc();
  if(!av_packet){printf("failed to alloc avpacket\n"); return false;}

  //post context
  
  int res;

  if (audio_stream_index < 0) {
      printf("Could not find stream.\n");
      return (1);
  }

  if ((av_codec_ctx = avcodec_alloc_context3(av_codec)) == NULL) {
      printf("Could not allocate codec context.\n");
      return (1);
  }

  if (avcodec_parameters_to_context(av_codec_ctx, av_format_ctx->streams[audio_stream_index]->codecpar) < 0) {
      printf("Could not setup codec context parameters.\n");
      return (1);
  }

  // Explicitly request non planar data.
  av_codec_ctx->request_sample_fmt = av_get_packed_sample_fmt(av_codec_ctx->sample_fmt);

  if (avcodec_open2(av_codec_ctx, av_codec, NULL) != 0) {
      printf("Could not open codec.\n");
      return (1);
  }

  if ((av_frame = av_frame_alloc()) == NULL) {
      printf("Could not alloc frame.\n");
      return (1);
  }

  av_init_packet(av_packet);

  int fd = open("raw", O_CREAT | O_WRONLY | O_TRUNC);
  //av_codec_ctx->request_sample_fmt = AV_SAMPLE_FMT_S32;

  // Decode frames.
  while ((res = av_read_frame(av_format_ctx, av_packet)) == 0) {
    // Does the packet belong to the correct stream?
    if (av_packet->stream_index != audio_stream_index) {
      av_packet_unref(av_packet);
      continue;
    }
    
    // We have a valid packet => send it to the decoder.
    if ((res = avcodec_send_packet(av_codec_ctx, av_packet)) != 0) {
      printf("Failed to send packet: %d.\n", res);
      break;
    }
    
    av_packet_unref(av_packet);
    res = avcodec_receive_frame(av_codec_ctx, av_frame);
    
    if (res == AVERROR(EAGAIN) || res == AVERROR_EOF)
      break;
    else if (res < 0) {
      printf("Failed to decode packet: %d.\n", res);
      return (1);
    }
    
    uint8_t output[4096 * 8];
    int size;
    //audio_pack_stream(av_codec_ctx, av_frame, output, &size);
    //write(fd, output, size);

    write(fd, av_frame->extended_data[0], av_frame->linesize[0]);
   
    /*
     res = swr_convert(swr_ctx, buf, dst_nb_samples, const_cast<const uint8_t **>(av_frame->extended_data), av_frame->nb_samples);
     if (res <= 0) {
     fprintf(stderr, "Failed to convert samples: %s\n", av_err2str(res));
     return (1);
     }*/
  }
  av_frame_free(&av_frame);
  avcodec_close(av_codec_ctx);
  avcodec_free_context(&av_codec_ctx);
  close(fd);
  return (0);
}


void audio_pack_stream(AVCodecContext* codec_ctx, AVFrame *frame, uint8_t *dst, int *size)
{
    int bytes = av_get_bytes_per_sample(codec_ctx->sample_fmt);
    int actual = 0;

    for (int i = 0; i < frame->nb_samples; i++) {
        for(int j = 0; j < codec_ctx->ch_layout.nb_channels; j++)
            for (int k = 0; k < bytes; k++)
                dst[*size++] = frame->extended_data[j][actual + k];
        actual += bytes;
    }
    return (size);
}


//---------------------------



int decode_audio2(VideoReaderState* state, const char * filename)
{
  
  auto& width = state->width;
  auto& height = state->height;
  auto& time_base = state->time_base;
  auto& av_format_ctx = state->av_format_ctx;
  auto& av_codec_ctx = state->av_codec_ctx;
  auto& video_stream_index = state->video_stream_index;
  auto& audio_stream_index = state->audio_stream_index;
  auto& av_frame = state->av_frame;
  auto& av_packet = state->av_packet;
  
  //Open file using libavformat
  av_format_ctx = avformat_alloc_context();
  if(!av_format_ctx)
  {
    printf("rip no av format ctx");
    return false;
  }
  
  if(avformat_open_input(&av_format_ctx, filename, NULL, NULL) != 0)
  {
    printf("couldn't open video file");
    return false;
  }
  
  //find the first valid video stream within the file
  audio_stream_index = -1;
  AVCodecParameters* av_codec_params;
  const AVCodec* av_codec;
  for(int i = 0; i < av_format_ctx->nb_streams; ++i)
  {
    av_codec_params = av_format_ctx->streams[i]->codecpar;
    av_codec = avcodec_find_decoder(av_codec_params->codec_id);
    
    if(!av_codec)
    {
      continue;
    }
    
    if(av_codec_params->codec_type == AVMEDIA_TYPE_AUDIO)
    {
      audio_stream_index = i;
      break;
    }
    
    
    int j = 1;
    
  }
  
  if(video_stream_index == -1)
  {
    printf("couldn't find video stream file\n");
    return 1;
  }
  
  //setup codec context for the decoder
  av_codec_ctx = avcodec_alloc_context3(av_codec);
  if(!av_codec_ctx)
  {
    printf("couldn't create avcodeccontext \n");
    return 1;
  }
  
  if(avcodec_parameters_to_context(av_codec_ctx, av_codec_params) < 0)
  {
    printf("couldn't init avcodec context");
  }
  
  if(avcodec_open2(av_codec_ctx, av_codec, NULL)< 0)
  {
    printf("couldn't open codec");
    return 1;
  }
  
  av_frame = av_frame_alloc();
  if(!av_frame){printf("failed to alloc avframe\n"); return false;}
  av_packet = av_packet_alloc();
  if(!av_packet){printf("failed to alloc avpacket\n"); return false;}

  
  int res;

  if (audio_stream_index < 0) {
      printf("Could not find stream.\n");
      return (1);
  }

  if ((av_codec_ctx = avcodec_alloc_context3(av_codec)) == NULL) {
      printf("Could not allocate codec context.\n");
      return (1);
  }

  if (avcodec_parameters_to_context(av_codec_ctx, av_format_ctx->streams[audio_stream_index]->codecpar) < 0) {
      printf("Could not setup codec context parameters.\n");
      return (1);
  }

  // Explicitly request non planar data.
  av_codec_ctx->request_sample_fmt = av_get_packed_sample_fmt(av_codec_ctx->sample_fmt);

  if (avcodec_open2(av_codec_ctx, av_codec, NULL) != 0) {
      printf("Could not open codec.\n");
      return (1);
  }

  if ((av_frame = av_frame_alloc()) == NULL) {
      printf("Could not alloc frame.\n");
      return (1);
  }

  av_init_packet(av_packet);

  int fd = open("raw", O_CREAT | O_WRONLY | O_TRUNC);

  // Decode frames.
  while ((res = av_read_frame(av_format_ctx, av_packet)) == 0) {
      // Does the packet belong to the correct stream?
      if (av_packet->stream_index != audio_stream_index) {
          av_packet_unref(av_packet);
          continue;
      }

      // We have a valid packet => send it to the decoder.
      if ((res = avcodec_send_packet(av_codec_ctx, av_packet)) != 0) {
          printf("Failed to send packet: %d.\n", res);
          break;
      }

      av_packet_unref(av_packet);
      res = avcodec_receive_frame(av_codec_ctx, av_frame);

      if (res == AVERROR(EAGAIN) || res == AVERROR_EOF)
          break;
      else if (res < 0) {
          printf("Failed to decode packet: %d.\n", res);
          return (1);
      }

      write(fd, av_frame->extended_data[0], av_frame->linesize[0]);
  }
  av_frame_free(&av_frame);
  avcodec_close(av_codec_ctx);
  avcodec_free_context(&av_codec_ctx);
  close(fd);
  return (0);
}
