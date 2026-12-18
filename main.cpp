#include "KVNE_renderer.h"

int main(){
    KVNE::About::Engine();
    KVNE::About::License();
    KVNE::About::LibrariesUsed();

    KVNE::System::GPU = true;
    KVNE::Init();

    while(KVNE::Running()){
        KVNE::Update();

        KVNE::Render();
    }

    KVNE::cleanup();
}