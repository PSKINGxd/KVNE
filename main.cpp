#include "KVNE_renderer.h"

int main(){
    KVNE::About::Engine();
    KVNE::About::License();
    KVNE::About::LibrariesUsed();

    KVNE::System::GPU = true;
    KVNE::Init();

    while(KVNE::Running()){
        KVNE::Update();

        KVNE::Draw::Rectangle(0, 0, 40, 60);
        KVNE::Draw::RectangleBound(100, 200, 50, 50);

        KVNE::Render();
    }

    KVNE::cleanup();
}