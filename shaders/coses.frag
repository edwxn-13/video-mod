#version 330 core 
varying vec2 uvs;

uniform float deltaTime;
uniform float clock;
uniform sampler2D newTex;
uniform int swidth;
uniform int sheight;
uniform float saspect;

uniform float amp0;
uniform float amp1;
uniform float amp2;
uniform float amp3;
uniform float amp4;
uniform float amp5;
uniform float volume;


float lerp(float a, float b, float t)
{
  return a + t * (b - a);
}

float rand (vec2 st) {
  return fract(sin(dot(st.xy, vec2(12.9898,78.233)))*43758.5453123);
}

mat2 rotate(float angle)
{
  return mat2(cos(angle), -sin(angle), sin(angle), cos(angle));
}


float QuadCurve(vec2 uv, float p, float a, float b, float c, float d, float e, float f){
  
  float x = uv.x,
  y = uv.y;
  
  return p/abs(a*x*x + 2.*b*x*y + c*y*y + d*x + e*y -f);
}

float noise(vec2 p){
  vec2 ip = floor(p);
  vec2 u = fract(p);
  u = u*u*(3.0-2.0*u);
  
  float res = mix(
                  mix(rand(ip),rand(ip+vec2(1.0,0.0)),u.x),
                  mix(rand(ip+vec2(0.0,1.0)),rand(ip+vec2(1.0,1.0)),u.x),u.y);
  return res*res;
}

vec2 generate_square(vec2 uv, float seed)
{
  float new_x = uv.x;
  float new_y = uv.y;
  
  float square_length = 0.2 + seed;
  float square_height = 0.2 + seed;
  
  float xcornerpos = 0.5 - (square_length/2.0);
  float ycornerpos = 0.5 - (square_height/2.0);
  
  float endcornerx = xcornerpos + square_length;
  float endcornery = ycornerpos + square_height;
  
  if (uv.x > xcornerpos && uv.x < endcornerx && uv.y > ycornerpos && uv.y < endcornery)
  {
    new_y = uv.y + sin(0.2 * seed * clock);
    new_x = uv.x + cos(0.2 * seed * clock);
  }
  
  return vec2(new_x,new_y);
}

float add_uv(float a, float b)
{
  float uv = a + b;
  
  if(uv > 1.0)
  {
    uv = uv - 1.0;
  }
  
  return uv;
  
}


vec2 generate_square_complex(vec2 uv, float seed, float xl, float yh, vec2 offset)
{
  float new_x = uv.x;
  float new_y = uv.y;
  
  float square_length = xl;
  float square_height = yh;
  
  float xcornerpos = 0.5 - (square_length/2.0);
  float ycornerpos = 0.5 - (square_height/2.0);
  
  float endcornerx = xcornerpos + square_length;
  float endcornery = ycornerpos + square_height;
  
  if (uv.x > xcornerpos + offset.x && uv.x < endcornerx + offset.x && uv.y > ycornerpos + offset.y && uv.y < endcornery + offset.y)
  {
    new_y = add_uv(seed, uv.y) + (noise(uv) * seed) * seed;
    new_x = add_uv(seed, uv.x) + (noise(uv) * seed) * seed;
  }
  
  return vec2(new_x,new_y);
}


vec2 generate_variable_square(vec2 uv, float seed, float sx, float sy, float ex, float ey, float scale, float speed)
{
  float new_x = uv.x;
  float new_y = uv.y;
  
  if (uv.x > sx && uv.x < (ex) + seed && uv.y > sy && uv.y < ey + seed)
  {
    new_y = uv.y/1.5 * seed;
    new_x = uv.x/1.5 * seed;
  }
  
  vec2 newV =  vec2(new_x,new_y);
  return newV;
}


void main()
{
  float chrom_scale = 0.05;
  float r_offset = 0.02 * chrom_scale;
  float g_offset = 0.05 * chrom_scale;
  float b_offset = 0.09 * chrom_scale;
  
  vec3 high_end = vec3(amp0, amp1, amp2);
  vec3 low_end = vec3(amp3, amp4, amp5);
  
  vec2 audio_matrix = vec2(length(low_end), length(high_end));
  
  vec4 amp_matrix = vec4(amp2,amp3,amp4,amp5);
  
  vec2 uv = (uvs + 0.5);
  float offset = (0.01 * rand(uv)) + (0.03 * rand(uv) * length(audio_matrix));

  int clock_int = int(clock);
  
  //uv = generate_square(uv, amp3/8.0);
  
  if(length(low_end) > 0.5)
  {
    uv = generate_square_complex(uv, length(audio_matrix), 0.95, 0.95, vec2(0.0,0.0));
  }
  
  if(length(high_end) > 0.2)
  {
    uv = generate_square_complex(uv, length(audio_matrix), 0.8, 0.8, vec2(0.4 + (length(low_end)/10.0), length(high_end)/10.0));
  }
  
  if(amp0 > 0.5)
  {
    uv = generate_square_complex(uv, amp0/8.0, 0.4, 0.5, vec2(-0.2, -0.2));
    uv = generate_square_complex(uv, amp0/2.0, 0.4, 0.9, vec2(-amp0, amp0));
    
  }
  
  if(amp1 > 0.1)
  {
    uv = generate_square_complex(uv, amp1/2.0, 0.4, 0.6, vec2(-0.4, 0.5));
    uv = generate_square_complex(uv, amp1/2.0, amp1 + 0.2, amp1, vec2(-0.4 + amp1, 0.5));
    
  }
  
  
  if(amp2 > 0.1)
  {
    uv = generate_square_complex(uv, amp2/2.0, 0.4, 0.7, vec2(0.0, 0.0));
    uv = generate_square_complex(uv, amp2/2.0, 0.4 + amp2, 0.4, vec2(amp2/2.0, amp2/1.2));
  }
  
  if(amp3 > 0.1)
  {
    uv = generate_square_complex(uv, amp3/2.0, 0.5, amp3 + 0.1, vec2(-0.2, 0.0));
  }
  
  if(amp4 > 0.1)
  {
    uv = generate_square_complex(uv, amp4/2.0, 0.5, 0.3, vec2(amp4, -amp4));
  }
  
  if(amp5 > 0.1)
  {
    uv = generate_square_complex(uv, amp5/2.0, amp5 + 0.1, amp5/2.0 + 0.1, vec2(amp5/2.0, -amp5));
  }
  
  //uv = generate_variable_square(uv, amp2, 0.4, 0.2, 0.6, 0.4, 1.0, 0.2);
  
  //vec2 generate_variable_square(vec2 uv, float seed, float sx, float sy, float ex, float ey, float scale, float speed)
  
  //colour offset
  vec4 r_col = texture2D(newTex, -uv + r_offset);
  vec4 g_col = texture2D(newTex, -uv + g_offset);
  vec4 b_col = texture2D(newTex, -uv + b_offset);
  //end offset
  
  
  vec4 background = texture2D(newTex, (-uv));
  
  
  //pixelcode
  
  float Pixels = 1024.0 * 8.0;
  
  float pixel_factor = length(audio_matrix) * 40.0;
  float dx = 4.0 * pixel_factor * (1.0 / Pixels);
  float dy = 4.0 * pixel_factor * (1.0 / Pixels);
  
  vec2 Coord = vec2(dx * floor(uv.x / dx), dy * floor(uv.y / dy));
  
  //multi
  vec2 rCoord = vec2(dx * floor(uv.x / dx), dy * floor(uv.y / dy)) + r_offset;
  vec2 gCoord = vec2(dx * floor(uv.x / dx), dy * floor(uv.y / dy)) + g_offset;
  vec2 bCoord = vec2(dx * floor(uv.x / dx), dy * floor(uv.y / dy)) + b_offset;
  
  vec4 r_pixel = texture2D(newTex, (-rCoord) + offset);
  vec4 g_pixel = texture2D(newTex, (-gCoord) + offset);
  vec4 b_pixel = texture2D(newTex, (-bCoord) + offset);
  
  background = r_pixel + g_pixel + b_pixel;
  background.w = 1.0;
  //end multi
  
  //pixels
  //background = texture2D(newTex, (-Coord));
  
  //normal
  background = texture2D(newTex, (-uv));
  
  background = vec4(background.x, background.y, background.z, 1.0);

  //stylised
  //background = vec4(background.x - length(low_end), background.y, background.z - length(high_end), 1.0);
  
  //end
  
  gl_FragColor = background;
}




