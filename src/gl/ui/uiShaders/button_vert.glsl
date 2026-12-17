#version 430 core

layout(location = 0) in vec3 pos;
layout(location = 1) in vec4 lc;
layout(location = 2) in vec4 hc;
layout(location = 3) in vec4 bc;
layout(location = 4) in vec4 sc;
layout(location = 5) in vec4 bnds;
layout(location = 6) in vec4 bdat; //xy --> vec2 shadowOff, z --> float borderThickness, w --> float shadowBlurr
layout(location = 7) in float cr;

out vec4 rawBounds;
out vec4 lColor, hColor, bColor, sColor;
out vec4 posf; //w component --> cr / corner radius
out vec4 borderDat; //xy --> vec2 shadowOff, z --> float borderThickness, w --> float shadowBlurr

uniform mat4 ui_proj;
//uniform mat4 ui_model;

void main() {
    posf = vec4(pos, 1.0);
    //posf = vec4(pos, 1.0);
    rawBounds = bnds;
    lColor = lc;
    hColor = hc;
    bColor = bc;
    sColor = sc;
    borderDat = bdat;
    gl_Position = ui_proj * posf;

    posf.w = cr;
}