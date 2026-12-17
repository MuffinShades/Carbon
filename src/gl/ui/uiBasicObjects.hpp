//contains all the basic ui objects that dont need much code
#include "ui.hpp"
#include "uiWin.hpp"
#include "../../ttf_render.hpp"
#include "../../content.hpp"

enum UIFontWeight {
    Thin = 100,
    ExtraLight = 200,
    Light = 300,
    Normal = 400,
    Medium = 500,
    SemiBold = 600,
    Bold = 700,
    ExtraBold = 800,
    Black = 900
};

struct UITextStyle {
    FontInst *font = nullptr;
    i32 font_size = 25;
    Color font_color = Color(0, 0, 0);
    bool bold = false, italic = false, underline = false, strikethrough = false;
    i32 font_weight = (i32) UIFontWeight::Normal;
};

class UIText : public UIObject {
private:
    static FontInst defFont;
    std::string txt = "";
    UITextStyle textStyle;

    static Shader texShader;
    GenericFontProperties translatedProp;

    const char *cstr = nullptr;
    
    void _translateFontProps();
public:
    UIText(){}

    static UIText *createNew(std::string str);

    void render(graphics *g, mat4 mmat, vec2 outputDim) override;

    void setText(std::string str);
    void setFont(FontInst *font);
    void setFontPtSize(u32 pt);
    std::string getText();
};

struct UIButtonStyle : public UIStyle {
public:
    UIColor backgroundColor;
    UIGradient backgroundGradient;
    UITextStyle textStyle;
    USpec borderThickness = UI_VAL_SCALAR(1.0f);
    USpec borderRadius = UI_VAL_SCALAR(0.0f);
    UIColor borderColor;
    struct {
        USpec xOff = UI_VAL_SCALAR(0.0f), 
              yOff = UI_VAL_SCALAR(0.0f), 
              spread = UI_VAL_SCALAR(0.0f), 
              thick = UI_VAL_SCALAR(0.0f);
    } dropShadow;
};

class UIButton : public UIObject {
private:
    static FontInst defFont;
    static RenderState *btRenderState;
    static bool btRsCreated;
    std::string label = "";
    UITextStyle textStyle;
    UIButtonStyle btnStyle;
    static Shader buttonShader;
    static void verify_shader(graphics *g);

    const char *cstr = nullptr;
public:
    UIButton(){}

    static UIButton *createNew(std::string label, vec4 size, UIButtonStyle btnStyle, UITextStyle textStyle);

    void render(graphics *g, mat4 mmat, vec2 outputDim) override;
    void setStyle();
    void setLabel(std::string label);
    std::string getLabel();

    static void closeButtonService();
};

class UIImage : public UIObject {
private:
    BindableTexture iTex;
    static Shader genericImgDispShader;
public:
    UIImage(){}

    static UIImage *createNew(ContentSrc src);

    void render(graphics *g, mat4 mmat, vec2 outputDim) override;
    void setImg(ContentSrc src);
};