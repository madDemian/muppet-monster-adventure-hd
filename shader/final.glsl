#version 330 core
in vec2 uv;uniform sampler2D u_src;uniform vec2 u_scale;uniform int u_crt;out vec4 o;
#define T(x) texture(u_src,x).rgb
#define L(x) dot(T(x),vec3(.3,.6,.1))
void main(){
vec2 s=u_scale/vec2(textureSize(u_src,0)),n=clamp(ceil(u_scale),1.,4.);
vec3 c=vec3(0),m=c,b=c;
for(int i=0;i<16;i++){vec2 k=vec2(i%4,i/4);if(k.x<n.x&&k.y<n.y)c+=T(uv+((k+.5)/n-.5)*s);}
c/=n.x*n.y;
if(u_crt>0){
float q=float(u_crt)*.5,a=6.3*fract(53.*fract(dot(gl_FragCoord.xy,vec2(.0671,.0058))));
vec2 x=vec2(s.x,0),y=vec2(0,s.y),e=vec2(L(uv+y)-L(uv-y),L(uv-x)-L(uv+x));
if(length(e)>.08){e=normalize(e)*s;c=(c+T(uv+e)+T(uv-e)+T(uv+e*2.)+T(uv-e*2.))/5.;}
for(int i=0;i<32;i++){float r=float(i)*2.4+a;vec3 t=T(uv+sqrt(float(i)/32.)*vec2(.034,.06)*vec2(cos(r),sin(r)));m+=t/32.;b+=t*smoothstep(.5,1.,max(t.r,max(t.g,t.b)))/32.;}
vec3 w=vec3(.3,.6,.1);
c*=1.+q*clamp(dot(c-m,w)*1.2,-.3,.25);
c+=b*(1.-c)*.4*q;
c=max(mix(vec3(dot(c,w)),c,1.+.2*q),0.);
c=mix(c,c*c*(3.-2.*c),.3*q);
}
o=vec4(c,1);}
