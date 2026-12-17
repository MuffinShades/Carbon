#version 430 core

in vec4 rawBounds;
in vec4 lColor, hColor, bColor, sColor;
in vec4 posf; //w component --> cr / corner radius
in vec4 borderDat; //xy --> vec2 shadowOff, z --> float borderThickness, w --> float shadowBlurr

out vec4 FragColor;

vec4 bounds;

/*struct Button {
    float x,y,w,h,cr;
    vec3 bgColor;
    float borderThickness;
    vec2 shadowOff;
    float shadowBlurr;
};*/

//uniform Button b;

float btn_sdf(vec2 p) {
    vec2 bb = bounds.zw * 0.5 - 1.0;
    p = (p - bounds.xy) - (bounds.zw * 0.5);
    vec2 d = abs(p) - bb + posf.w;
    return min(max(d.x,d.y),0.0) + length(max(d,0.0)) - posf.w;
}

float btn_sdf2(vec2 p) {
    vec2 bb = bounds.zw * 0.5;
    p = (p - bounds.xy) - (bounds.zw * 0.5);
    vec2 d = abs(p) - bb;
    return min(max(d.x,d.y),0.0) + length(max(d,0.0));
}

void main()
{
    bounds = floor(rawBounds);
    vec2 pos2 = posf.xy + (borderDat.z - floor(borderDat.z));
    //vec2 pos2 = posf.xy;
    float bsdf = btn_sdf(pos2);

    vec2 buv = pos2 - bounds.xy;
    buv.x /= bounds.z;
    buv.y /= bounds.w;
    vec4 bgColor = mix(hColor,lColor,clamp(buv.y, 0.0, 1.0)); //create simple gradient

    //bgColor = vec4(0.0,buv.y,buv.y,1.0);

    float af = fwidth(bsdf);
    float bblend = 1.0 - smoothstep(-af*0.5,af*0.5, bsdf+borderDat.z),
          oblend = 1.0 - smoothstep(-af*0.5,af*0.5, bsdf);
    FragColor = mix(bColor, bgColor, bblend);
    FragColor.a *= oblend;

    //FragColor = vec4(bblend,0.0,0.0,1.0);

    //if (FragColor.a * oblend <= 0.0) FragColor = vec4(1.0,0.0,1.0,1.0);
    /*if (FragColor.a * oblend <= 0.0) {
        if (btn_sdf2(pos2) > 0.0f) {
            FragColor = vec4(1.0,0.0,1.0,1.0);
        } else {
            FragColor = vec4(1.0,1.0,0.0,1.0);
        }
    }*/
    if (FragColor.a * oblend <= 0.0) discard;
}