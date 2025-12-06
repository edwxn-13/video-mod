
extern "C"{
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <inttypes.h>
#include <libswscale/swscale.h>
}
bool load_frame(const char* filename, int* width_out, int* height_out, unsigned char** data_out)
{
  
  //Open file using libavformat
  AVFormatContext* av_format_ctx = avformat_alloc_context();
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
  int video_stream_index = -1;
  AVCodecParameters* av_codec_params;
  const AVCodec* av_codec;
  for(int i = 0; i < av_format_ctx->nb_streams; ++i)
  {
    auto stream = av_format_ctx->streams[i];
    av_codec_params = av_format_ctx->streams[i]->codecpar;
    av_codec = avcodec_find_decoder(av_codec_params->codec_id);
    
    if(!av_codec)
    {
      continue;
    }
    
    if(av_codec_params->codec_type == AVMEDIA_TYPE_VIDEO)
    {
      video_stream_index = i;
      break;
    }
    

    int j = 1;
    
  }
  
  if(video_stream_index == -1)
  {
    printf("couldn't find video stream file \n");
    return false;
  }
  
  //setup codec context for the decoder
  AVCodecContext* av_codec_ctx = avcodec_alloc_context3(av_codec);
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
  
  AVFrame* av_frame = av_frame_alloc();
  if(!av_frame){printf("failed to alloc avframe\n"); return false;}
  AVPacket * av_packet = av_packet_alloc();
  if(!av_packet){printf("failed to alloc avpacket\n"); return false;}
  
  while(av_read_frame(av_format_ctx, av_packet) >= 0){
    if(av_packet->stream_index != video_stream_index)
    {
      continue;
    }
    int response = avcodec_send_packet(av_codec_ctx, av_packet);
    if(response < 0){ printf("failed to decode packet: %s\n", av_err2str(response)); return false;}
    response = avcodec_receive_frame(av_codec_ctx, av_frame);
    if(response == AVERROR(EAGAIN) || response == AVERROR_EOF)
    {
      continue;
    } else if (response < 0){
      printf("error : failed to decode packet : %s\n", av_err2str(response));
    }
    
    av_packet_unref(av_packet);

    break;
  }
  
  uint8_t* data = new uint8_t[av_frame-> width * av_frame->height * 4];
  
  SwsContext* sws_scaler_ctx = sws_getContext(av_frame->width, av_frame->height, av_codec_ctx->pix_fmt,
                                              av_frame->width, av_frame->height, AV_PIX_FMT_RGB0,
                                              SWS_BICUBIC, NULL, NULL, NULL);
  if(!sws_scaler_ctx)
  {
    printf("no scaler ctx");
    return false;
  }
  
  u_int8_t* dest[4] = {data, NULL, NULL, NULL};
  int dest_linesize[4] = {av_frame->width * 4, 0, 0, 0};
  sws_scale(sws_scaler_ctx, av_frame->data, av_frame->linesize, 0, av_frame->height, dest, dest_linesize);
  sws_freeContext(sws_scaler_ctx);
  
  *width_out = av_frame->width;
  *height_out = av_frame->height;
  *data_out = data;
  

  avformat_close_input(&av_format_ctx);
  avformat_free_context(av_format_ctx);
  av_frame_free(&av_frame);
  av_packet_free(&av_packet);
  avcodec_free_context(&av_codec_ctx);
  
  return true;
}
