#pragma once

#include <memory>
#include <utility>

#define GLT_IMPLEMENTATION
#include <gltext.h> /* https://github.com/vallentin/glText */
#include "core_types.hpp"
#include "Error.hpp"

using namespace core;

struct TextColor { f32 r, 
                       g, 
                       b, 
                       a; };
struct TextPos   { f32 x, 
                       y, 
                       scale; };

struct
GLTtextDeleter {
    void
    operator()(
        GLTtext* t
    ) const {
        if(t)
            gltDestroyText(t);
    }
};

class
    Text 
{
private:
    TextColor color_;
    TextPos   position_;
    Box<GLTtext, 
        GLTtextDeleter> text_;

    explicit
    Text(
        Box<GLTtext, 
            GLTtextDeleter> text,
        const TextColor color,
        const TextPos position
    ): color_(color), 
        position_(position), 
        text_(std::move(text)) {}
public:
    static Result<Text>
    create(
        const str& content,
        const TextColor color,
        const TextPos position
    ){
        if(content.empty())
            return Err::warn("text content is empty");

        Box<GLTtext, 
            GLTtextDeleter> text(gltCreateText(),
                                GLTtextDeleter{});
        if(!text)
            return Err::crit("failed to create text");

        gltSetText(text.get(),
                    content.c_str());
        return Text(std::move(text),
                                color,
                                position);
    }

    void
    display_2D(
        void
    ){
        gltColor(color_.r,
                 color_.g,
                 color_.b,
                 color_.a);
        gltBeginDraw();
        gltDrawText2D(text_.get(),
                      position_.x,
                      position_.y,
                      position_.scale);
        gltEndDraw();
    }

    void
    set_pos(
        f32 x,
        f32 y,
        f32 scale = -1.f
    ){
        f32 applied_scale = scale < 0.f
                                ? this->position_
                                       .scale
                                : scale;
        this->position_ = { x, y,
                            applied_scale };
    }

    TextPos
    get_pos(
        void
    ){ return position_; }

    void
    set_color(
        f32 r,
        f32 g,
        f32 b,
        f32 a
    ){ this->color_ = { r, g, b, a }; }

    TextColor
    get_color(
        void
    ){ return color_; }
};
