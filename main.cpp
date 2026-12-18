#include "KVNE_renderer.h"

int main(){
    KVNE::Window::name = "KVN Engine";
    KVNE::Window::width = 800;
    KVNE::Window::height = 600;
    KVNE::System::GPU = true;
    KVNE::System::Vsync = true;
    KVNE::Start::Init();

    KVNE::MainRectColor::colorR = 255;
    KVNE::MainRectColor::colorG = 100;
    KVNE::MainRectColor::colorB = 50;

    while(KVNE::Running()){
        KVNE::Update();

        KVNE::Draw::Point(50, 50);
        KVNE::Draw::Line(100, 100, 300, 200);

        KVNE::Draw::HorizontalLine(100, 250, 200);
        KVNE::Draw::VerticalLine(350, 100, 150);

        KVNE::Draw::Rectangle(10, 100, 40, 60);
        KVNE::Draw::RectangleBound(100, 200, 50, 50);

        KVNE::Draw::Circle(450, 200, 50);
        KVNE::Draw::FilledCircle(600, 200, 50);

        KVNE::Render();
    }

    KVNE::cleanup();
}