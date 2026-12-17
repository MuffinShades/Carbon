#include "uiBasicObjects.hpp"
#include "../graphics.hpp"
#include "../geometry/rect.hpp"

#define BASICIMGDISP_SHADER_VERT ""
#define BASICIMGDISP_SHADER_FRAG ""

#define DEFFONT_SRC "C:\\Windows\\Fonts\\arial.ttf"

//Shader UIText::texShader;

FontInst UIText::defFont;

void UIText::_translateFontProps() {
    this->translatedProp.scale.pt = this->textStyle.font_size;
    this->translatedProp.style.italic = this->textStyle.italic;
    this->translatedProp.style.color = this->textStyle.font_color;
}

void UIText::render(graphics *g, mat4 mmat, vec2 outputDim) {
    if (!g)
        return;

    if (!defFont.good) {
        defFont = ttfRender::GenerateUnicodeMSDFSubset(DEFFONT_SRC, UnicodeRange::SimpleAlphabet, sdf_width_dim(64), true);
    }

    /*char defText[] = {'N','U','L','T','X','T','\0'};
    char *str = const_cast<char*>(this->cstr);

    if (!str)
        str = defText;*/
    char *str;
    str = const_cast<char*>(this->txt.c_str());

    FontInst *fnt = &defFont;

    if (this->textStyle.font) {
        fnt = this->textStyle.font;
    }
    
    g->RenderString(fnt, this->bounds.x, this->bounds.y, 0.0f, str, this->translatedProp, true);
}

void UIText::setText(std::string str) {
    this->txt = str;
}

void UIText::setFont(FontInst *font) {
    if (!font)
        return;

    this->textStyle.font = font;
}

std::string UIText::getText() {
    return this->txt;
}

UIText *UIText::createNew(std::string str) {
    UIText _fill;
    UIText *text = UI::_allocObj<UIText>(&_fill);

    if (!text) {
        std::cout << "Failed to create text object. Make sure you called UI::load or something" << std::endl;
        return nullptr; 
    }

    text->setText(str);
    text->_translateFontProps();
    text->ini();

    return text;
}

void UIText::setFontPtSize(u32 pt) {
    if (pt == 0) return;

    this->textStyle.font_size = pt;   
    this->_translateFontProps(); 
}

Shader UIImage::genericImgDispShader;

void UIImage::render(graphics *g, mat4 mmat, vec2 outputDim) {
    if (!g) return;

    if (!genericImgDispShader.good()) {
        genericImgDispShader = Shader::LoadShaderFromFile(BASICIMGDISP_SHADER_VERT, BASICIMGDISP_SHADER_FRAG);
    }

    SimpleUIVert img_verts[6] = RECT_VERTS_EX(
        this->bounds.x,
        this->bounds.y,
        this->bounds.z,
        this->bounds.w,
        0.0f COMMA 0.0f COMMA 0.0f COMMA 0.0f,
        0.0f COMMA 0.0f COMMA 0.0f COMMA 0.0f,
        0.0f COMMA 0.0f COMMA 0.0f COMMA 0.0f,
        0.0f COMMA 0.0f COMMA 0.0f COMMA 0.0f
    );

    //TODO: bind the image to slot 1

    //very simply draw the image
    g->RestoreDefaultRenderState();
    g->SetShader(&genericImgDispShader);
    genericImgDispShader.SetMat4("ui_proj", &mmat);
    g->RenderBegin();
    g->PushVerts(img_verts, sizeof(img_verts) / sizeof(SimpleUIVert), true);
    g->RenderFlush();
}

#define BUTTON_VERT_SRC "../../src/gl/ui/uiShaders/button_vert.glsl"
#define BUTTON_FRAG_SRC "../../src/gl/ui/uiShaders/button_frag.glsl"

FontInst UIButton::defFont;
RenderState *UIButton::btRenderState = nullptr;
Shader UIButton::buttonShader;
bool UIButton::btRsCreated = false;

struct UBtnVert {
/*

layout(location = 0) in vec3 pos;
layout(location = 1) in vec4 lc;
layout(location = 2) in vec4 hc;
layout(location = 3) in vec4 bc;
layout(location = 4) in vec4 sc;
layout(location = 5) in vec4 bnds;
layout(location = 6) in vec4 bdat; //xy --> vec2 shadowOff, z --> float borderThickness, w --> float shadowBlurr
layout(location = 7) in float cr;

*/
    f32 pos[3];
    f32 lColor[4], hColor[4], bColor[4], sColor[4];
    f32 bounds[4];
    f32 borderDat[4];
    f32 cr;
};

UIButton *UIButton::createNew(std::string label, vec4 size, UIButtonStyle btnStyle, UITextStyle textStyle) {
    UIButton _fill;

    _fill.btnStyle = btnStyle;
    _fill.textStyle = textStyle;
    _fill.label = label;
    _fill.bounds = size;

    UIButton *btn = UI::_allocObj<UIButton>(&_fill);

    if (!btn) {
        std::cout << "Failed to create button object. Make sure you called UI::load or something" << std::endl;
        return nullptr; 
    }

    //btn->setLabel(str);
    //text->_translateFontProps();
    //text->ini();

    return btn;
}

const RenderStateDescriptor btRsDesc = {
    .dynamic = true,
    .use_indicies = false
};

void UIButton::verify_shader(graphics *g) {
    if (!g)
        return;

    if (!buttonShader.good()) {
        buttonShader = Shader::LoadShaderFromFile(BUTTON_VERT_SRC, BUTTON_FRAG_SRC);

        if (!btRsCreated || !btRenderState) {
            if (btRenderState) {
                g->DeleteRenderState(btRenderState);
            }

            btRenderState = g->CreateNewRenderState(btRsDesc);

            if (!btRenderState) {
                std::cout << "error failed to create button render state!" << std::endl;
            } else {
                btRsCreated = true;
            }
        }

        g->SetRenderState(btRenderState);
        g->VertexDefineBegin(sizeof(UBtnVert));
        g->DefineVertexPart(0, vertexClassPart(UBtnVert, pos));
        g->DefineVertexPart(1, vertexClassPart(UBtnVert, lColor));
        g->DefineVertexPart(2, vertexClassPart(UBtnVert, hColor));
        g->DefineVertexPart(3, vertexClassPart(UBtnVert, bColor));
        g->DefineVertexPart(4, vertexClassPart(UBtnVert, sColor));
        g->DefineVertexPart(5, vertexClassPart(UBtnVert, bounds));
        g->DefineVertexPart(6, vertexClassPart(UBtnVert, borderDat));
        g->DefineVertexPart(7, vertexClassPart(UBtnVert, cr));
        g->VertexDefineEnd();
        g->RestoreDefaultRenderState();
    }
}

void UIButton::render(graphics *g, mat4 mmat, vec2 outputDim) {
    if (!g)
        return;

    this->verify_shader(g);

    struct {
        f32 lColor[4], hColor[4], bColor[4], sColor[4];
        f32 bounds[4];
        f32 borderDat[4];
        f32 cr;
    } vAdData = {
        //TODO: optimize this bad call bro
        .lColor = { this->btnStyle.backgroundColor.r, this->btnStyle.backgroundColor.g, this->btnStyle.backgroundColor.b, this->btnStyle.backgroundColor.a},
        .hColor = { this->btnStyle.backgroundColor.r, this->btnStyle.backgroundColor.g, this->btnStyle.backgroundColor.b, this->btnStyle.backgroundColor.a} ,
        .bColor = { this->btnStyle.borderColor.r, this->btnStyle.borderColor.g, this->btnStyle.borderColor.b, this->btnStyle.borderColor.a},
        .sColor = {0.0f, 0.0f, 0.0f, 1.0f},
        .bounds = {this->bounds.x, this->bounds.y, this->bounds.z, this->bounds.w},
        .borderDat = {
            this->btnStyle.dropShadow.xOff.v,
            this->btnStyle.dropShadow.yOff.v,
            this->btnStyle.borderThickness.v,
            this->btnStyle.dropShadow.spread.v
        },
        .cr = this->btnStyle.borderRadius.v
    };

    //TODO: add z-coord and fix the whole rect verts ex
    const f32 zPos = 0.0f;

    #define _btn_ad_inf \
        zPos COMMA \
        vAdData.lColor[0] COMMA vAdData.lColor[1] COMMA vAdData.lColor[2] COMMA vAdData.lColor[3] COMMA\
        vAdData.hColor[0] COMMA vAdData.hColor[1] COMMA vAdData.hColor[2] COMMA vAdData.hColor[3] COMMA\
        vAdData.bColor[0] COMMA vAdData.bColor[1] COMMA vAdData.bColor[2] COMMA vAdData.bColor[3] COMMA\
        vAdData.sColor[0] COMMA vAdData.sColor[1] COMMA vAdData.sColor[2] COMMA vAdData.sColor[3] COMMA\
        vAdData.bounds[0] COMMA vAdData.bounds[1] COMMA vAdData.bounds[2] COMMA vAdData.bounds[3] COMMA\
        vAdData.borderDat[0] COMMA vAdData.borderDat[1] COMMA vAdData.borderDat[2] COMMA vAdData.borderDat[3] COMMA\
        vAdData.cr

    vec4 sb = this->bounds;

    float adf = this->btnStyle.borderThickness.v - floorf(this->btnStyle.borderThickness.v);

    //sb.x = floorf(sb.x+adf)+0.5f+1.0f;
    //sb.y = floorf(sb.y+adf)+0.5f+1.1f;
    //sb.z = floorf((sb.z + this->btnStyle.borderThickness.v * 2.0f) * 0.5f) * 2.0f;
    //sb.w = floorf((sb.w + this->btnStyle.borderThickness.v * 2.0f) * 0.5f) * 2.0f;

    sb.z += this->btnStyle.borderThickness.v * 2.0f;
    sb.w += this->btnStyle.borderThickness.v * 2.0f;

    UBtnVert btnVerts[6] = RECT_VERTS_EX(
        sb.x,sb.y,sb.z,sb.w,
        _btn_ad_inf,_btn_ad_inf,_btn_ad_inf,_btn_ad_inf
    );

    /*UBtnVert btnVerts[6] = RECT_VERTS_EX(
        0.0f,
        0.0f,
        1.0f,
        1.0f,
        _btn_ad_inf,_btn_ad_inf,_btn_ad_inf,_btn_ad_inf
    );*/


    /*std::cout << "BTN BOUNDS: " << this->bounds.x << " " << this->bounds.y << " " << this->bounds.z << " " << this->bounds.w << std::endl;
    for (i32 i = 0; i < 6; i++) {
        std::cout << "\t" << btnVerts[i].pos[0] << " " << btnVerts[i].pos[1] << " " << btnVerts[i].pos[2] << std::endl;
    }*/

    g->SetRenderState(btRenderState);
    g->Resize(500, 500);

    glDisable(GL_DEPTH_TEST);

    g->SetShader(&buttonShader);

    buttonShader.SetMat4("ui_proj", &mmat);

    g->RenderBegin();
    g->PushVerts(btnVerts, 6, true);
    g->RenderFlush();

    FontInst *fnt = &defFont;

    if (this->textStyle.font) {
        fnt = this->textStyle.font;
    }

    GenericFontProperties fontProp;

    fontProp.scale.pt = 9;

    if (!defFont.good) {
        defFont = ttfRender::GenerateUnicodeMSDFSubset(DEFFONT_SRC, UnicodeRange::SimpleAlphabet, sdf_width_dim(64), true);
    }

    g->RenderString(fnt, sb.x, sb.y, 0.0f, this->label.c_str(), fontProp, true);
    std::cout << this->label << std::endl;
}

void UIButton::closeButtonService() {
    /*if (!g) {
        std::cout << "error failed to close button service, invalid graphics pointer" << std::endl;
        return;
    }*/

    if (btRenderState) {
        graphics::DeleteRenderState(btRenderState);
        btRsCreated = false;
    }
}