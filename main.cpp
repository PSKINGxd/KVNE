#include "KVNE_renderer.h"

int main(){
    KVNE::System::GPU = true;
    KVNE::Init();

    while(KVNE::Running()){
        
    }

    KVNE::cleanup();
}