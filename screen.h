#pragma once
#include <Array.h>
#include "widgets.h"
#include <string>

class Screen {
  public:
    uint8_t selection = 0;

    void addWidget(Widgets::Widget* widget);

    bool removeWidget(Widgets::Widget* widget);
    bool removeWidgetIndex(const uint8_t& index);

    int16_t getWidgetIndex(Widgets::Widget* widget);

    template <typename T> inline T* getWidget(const uint8_t index) { return (T*)getWidget(index); }
    Widgets::Widget* getWidget(const uint8_t& index);

    int16_t getWidgetIndexByTag(std::string tag);

    template <typename T> inline T* getWidgetByTag(std::string tag) { return (T*)getWidgetByTag(tag); }
    Widgets::Widget* getWidgetByTag(std::string tag);

    void nextSelection();
    void pressSelection();

    void draw();

    Screen();
    ~Screen();
  
  private:
    Array<Widgets::Widget*, 32> widgets;
};