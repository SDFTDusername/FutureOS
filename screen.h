#pragma once
#include <Vector.h>
#include "widgets.h"

class Screen {
  public:
    uint8_t selection = 0;

    void addWidget(Widgets::Widget* widget);
    void removeWidget(const uint8_t& index);
    Widgets::Widget* getWidget(const uint8_t& index);

    void nextSelection();
    void pressSelection();

    void draw();

    Screen();
    ~Screen();
  
  private:
    Widgets::Widget* widgetsArray[32];
    Vector<Widgets::Widget*> widgets;
};