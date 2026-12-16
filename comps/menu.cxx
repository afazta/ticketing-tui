#include "menu.hxx"
#include "nlohmann/json_fwd.hpp"
#include <algorithm>
#include <ftxui/component/app.hpp>
#include <ftxui/component/component.hpp>
#include <ftxui/component/component_options.hpp>
#include <ftxui/component/event.hpp>
#include <ftxui/component/mouse.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/dom/node.hpp>
#include <ftxui/ftxui.hpp>
#include <ftxui/screen/box.hpp>
#include <ftxui/screen/color.hpp>
#include <iterator>
#include <string>
using namespace nlohmann;
using namespace ftxui;

// function for upd list element when search, sorting or nothing happend 
void updListCinema(DataCinemaUI *datacinema) {
    datacinema->listFilmElement.clear();
    datacinema->listPositionElement.clear();
    auto d = datacinema->data;
    // state for using sort or not
    if(datacinema->useSort){
        std::sort(d.begin(), d.end(), [](const json& a, const json& b){
            return a["date"].get<std::string>() < b["date"].get<std::string>();
        });
    }
    // looping for build listing element
    for(auto it: d) {
        if(!datacinema->search.empty()) {
            std::string title = it["title"].get<std::string>();
            std::string search = datacinema->search;
            std::transform(title.begin(), title.end(), title.begin(), ::tolower);
            std::transform(search.begin(), search.end(), search.begin(), ::tolower);
            if(title.find(datacinema->search) == std::string::npos) continue;
        }
        auto isSelected = std::find(datacinema->selectedFilm.begin(), datacinema->selectedFilm.end(), it["index"].get<int>());
        auto *box = new Box;
        datacinema->listFilmElement.push_back(
            hbox({
                // separator() | color(Color::Yellow),
                emptyElement() | size(WIDTH, EQUAL, 1),
                vbox({
                    text("Title          : " + it["title"].get<std::string>()),
                    text("Release Date   : " + it["date"].get<std::string>()),
                    text("Price          : " + std::to_string(it["price"].get<int>())),
                    text("Start          : " + it["start"].get<std::string>()),
                    text("Select         : " + static_cast<std::string>(isSelected != datacinema->selectedFilm.end() ? "√" : "☓")),
                }),
                emptyElement() | size(WIDTH, EQUAL, 1),
            }) | reflect(*box)
        );
        datacinema->listPositionElement.push_back({
            .index = it["index"].get<int>(),
            .position = box
        });
        datacinema->listFilmElement.push_back(separator() | color(Color::GrayDark));
    }
}

// page main list cinema  
Component CinemaUI(DataCinemaUI *datacinema) {
    InputOption optionInputSearch;
    optionInputSearch.multiline = false;
    optionInputSearch.transform = [](InputState i){
        // i.element |= ;
        if(i.is_placeholder) i.element |= dim;
        i.element |= color(Color::White);
        return i.element;
    };
    auto inputSearch = Input(&datacinema->search, "search.....", optionInputSearch);

    auto container = Container::Vertical({
        inputSearch,
    });

    auto render = Renderer(container, [
            inputSearch, datacinema
        ]{
            updListCinema(datacinema);
            return vbox({
                hbox({
                    emptyElement() | size(WIDTH, EQUAL, 1),
                    text("// "),
                    separator() | color(Color::GrayDark),
                    inputSearch->Render(),
                    separator() | color(Color::GrayDark),
                    text(" ⥮") | reflect(datacinema->positionSort),
                    emptyElement() | size(WIDTH, EQUAL, 1),
                }),
                separator() | color(Color::GrayDark),
                vbox(datacinema->listFilmElement)
                | yflex
                | focusPositionRelative(datacinema->scrollX, datacinema->scrollY)
                | vscroll_indicator
                | hscroll_indicator
                | frame
                | reflect(datacinema->positionListUI),
            });
    });

    render |= borderStyled(Color::GrayDark);
    
    render |= CatchEvent([datacinema](Event e){
        // sorting button
        bool hovered = datacinema->positionSort.Contain(e.mouse().x, e.mouse().y);
        if(
            hovered &&
            e.is_mouse() &&
            e.mouse().button == Mouse::Left &&
            e.mouse().motion == Mouse::Pressed
        ){
            datacinema->useSort = !datacinema->useSort;
            return true;
        }
        
        // scrolling UI
        hovered = datacinema->positionListUI.Contain(e.mouse().x, e.mouse().y);
        float scrollY = datacinema->scrollY;
        float scrollX = datacinema->scrollX;
        if(hovered && e.is_mouse()){
            if(e.mouse().button == Mouse::WheelDown) datacinema->scrollY = std::min(1.0, scrollY + 0.05);
            if(e.mouse().button == Mouse::WheelUp) datacinema->scrollY = std::max(0.0, scrollY - 0.05);
            if(e.mouse().button == Mouse::WheelLeft) datacinema->scrollX = std::min(1.0, scrollX + 0.05);
            if(e.mouse().button == Mouse::WheelRight) datacinema->scrollX = std::max(0.0, scrollX - 0.05);
            // return true;
        }

        // select film
        for(auto d: datacinema->listPositionElement){
            bool hovered = d.position->Contain(e.mouse().x, e.mouse().y);
            if(
                hovered &&
                e.is_mouse() &&
                e.mouse().button == Mouse::Left &&
                e.mouse().motion == Mouse::Pressed
            ){
                auto found = std::find(datacinema->selectedFilm.begin(), datacinema->selectedFilm.end(), d.index);
                if(found != datacinema->selectedFilm.end()) {
                    auto posIdx = std::distance(datacinema->selectedFilm.begin(), found);
                    datacinema->selectedFilm.erase(datacinema->selectedFilm.begin() + posIdx);
                }
                else{
                    datacinema->selectedFilm.push_back(d.index);
                }
                return true;
            }
        }
        return false;
    });
    
    return render;
}