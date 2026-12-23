// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

export module wing.scroll_bar;

import wing.control;
import std;

export namespace wing {

enum class ScrollBarKind
{
    horizontal, vertical
};

class ScrollBar
{
public:
    ScrollBar(Control* owner_, ScrollBarKind kind_);
    void Show();
    void Hide();
    void Set(int min_, int max_, unsigned page_, int pos_);
    inline void SetMin(int min_) noexcept { min = min_; }
    inline void SetMax(int max_) noexcept { max = max_; }
    inline void SetPage(unsigned page_) noexcept { page = page_; }
    inline void SetPos(int pos_) noexcept { pos = pos_; }
    inline int Min() const noexcept { return min; }
    inline int Max() const noexcept { return max; }
    inline unsigned Page() const noexcept { return page; }
    inline int Pos() const noexcept { return pos; }
    inline bool IsVisible() const noexcept { return visible; }
    inline void SetVisible() noexcept { visible = true; }
    inline void ResetVisible() noexcept { visible = false; }
    void SetInfo();
    void GetInfo();
private:
    Control* owner;
    ScrollBarKind kind;
    bool visible;
    int min;
    int max;
    unsigned page;
    int pos;
};

} // wing
