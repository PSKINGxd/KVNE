#include "Reorite.h"

int main(){
    Reorite::Window::name = "Reorite Engine";
    Reorite::Window::width = 800;
    Reorite::Window::height = 600;
    Reorite::System::GPU = true;
    Reorite::System::Vsync = true;
    Reorite::Start::Init(false, true);

    Reorite::MainRectColor::colorR = 255;
    Reorite::MainRectColor::colorG = 100;
    Reorite::MainRectColor::colorB = 50;

    while(Reorite::Running()){
        Reorite::Update();

        Reorite::Draw::Point(50, 50);
        Reorite::Draw::Line(100, 100, 300, 200);

        Reorite::Draw::HorizontalLine(100, 250, 200);
        Reorite::Draw::VerticalLine(350, 100, 150);

        Reorite::Draw::Rectangle(10, 100, 40, 60);
        Reorite::Draw::RectangleBound(100, 200, 50, 50);

        Reorite::Draw::Circle(450, 200, 50);
        Reorite::Draw::FilledCircle(600, 200, 50);

        Reorite::Render();
    }

    Reorite::cleanup();

    return 0;
}