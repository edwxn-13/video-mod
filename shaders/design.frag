varying vec2 uvs;

uniform float deltaTime;
uniform float clock;
uniform sampler2D newTex;
uniform int swidth;
uniform int sheight;
uniform float saspect;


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

    vec4 amp_matrix = vec4(amp2,amp3,amp4,amp5);
    
    vec2 uv = 0.8 * (uvs + 0.5);
    vec2 col_uv = 0.8 * uv;
    float offset = 0.05 * rand(uv);
    
    
    float warp_amp = 0.2;
    
    for(float i = 1.0; i < 1.0 * length(amp_matrix); i ++ ) {
       float oscillationX = sin(i * 0.5 + clock * 0.25) * cos(clock + col_uv.y * 1.5) + offset;
       float oscillationY = cos(i * 0.7 + clock * 0.35) * sin(clock + col_uv.x * 1.2);
       
        col_uv.x += warp_amp / i * (oscillationX + 0.2 * sin(clock * 0.6 + col_uv.y * 3.0));
        col_uv.y += warp_amp / i * (oscillationY + 0.3 * cos(clock * 0.8 + col_uv.x * 2.5));
    }

    vec4 warp_col = texture2D(newTex, -col_uv + offset);
    vec4 frag_col = texture2D(newTex, -uv  + offset);
    
    frag_col = vec4(frag_col.x, frag_col.y - warp_col.x, frag_col.z, warp_col.x * length(amp_matrix));
    
    gl_FragColor = frag_col;
}



