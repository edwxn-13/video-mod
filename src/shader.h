#pragma once
#include <vector>

#define STB_IMAGE_IMPLEMENTATION

struct Frame
{
    unsigned char * frame;
    int width;
    int height;
};

using Video = std::vector<Frame>;

unsigned int LoadTexture(const char * filename);
unsigned int LoadTextureLite(const char * filename, unsigned int &texture);
Video LoadVideo(std::string video_name, int frame_num);
unsigned int NewFrame(Video video, int frame_num, const char * filename, unsigned int &texture);
