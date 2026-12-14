#pragma once
#include "nlohmann/json.hpp"
#include <ftxui/component/app.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/screen/box.hpp>
#include <string>
#include <vector>

typedef struct {
    int index;
    ftxui::Box *position;
}dPosElement;

typedef struct {
    float scrollX;
    float scrollY;
    bool useSort;
    std::string search;
    ftxui::Box positionListUI;
    ftxui::Box positionSort;
    int sizeData;
    std::vector<int> selectedFilm;
    nlohmann::json data;
    ftxui::Elements listFilmElement;
    std::vector<dPosElement> listPositionElement;
}DataBioskopUI;

ftxui::Component BioskopUI(DataBioskopUI *databioskop);