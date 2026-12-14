#include "menu.hxx"
#include <ftxui/component/app.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/screen/box.hpp>

ftxui::Component SimpleButton(std::string name, bool usingflex, bool usingfiller, ftxui::Decorator selfColor, ftxui::Box *box);
int readingBioskopFile(DataBioskopUI *databioskop);