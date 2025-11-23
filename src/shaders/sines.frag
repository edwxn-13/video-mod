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


void main()
{
    float chrom_scale = 0.004;
    float r_offset = 0.02 * chrom_scale;
    float g_offset = 0.05 * chrom_scale;
    float b_offset = 0.09 * chrom_scale;

    vec4 amp_matrix = vec4(amp2,amp3,amp4,amp5);
    
    vec2 uv = 4.0 * (uvs + 0.5);
    float offset = 0.009 * rand(uv);

    vec4 r_col = texture2D(newTex, -uv  + offset + r_offset);
    vec4 g_col = texture2D(newTex, -uv  + offset + g_offset);
    vec4 b_col = texture2D(newTex, -uv  + offset + b_offset);

    vec4 frag_col = r_col + g_col + b_col;
    frag_col = vec4(frag_col.x, frag_col.y, frag_col.z, 1.0);
    vec4 background = texture2D(newTex, (-uv * 0.25));
    
    vec4 final_col = mix(frag_col, background, amp0 * cos(uv.y + clock) * sin(uv.x + clock));
    final_col.w = 1.0;
    gl_FragColor = final_col;
}




