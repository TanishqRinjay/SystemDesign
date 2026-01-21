#include<bits/stdc++.h>
using namespace std;

class Desktop{
    string monitor;
    string keyboard;
    string mouse;
    string speaker;
    string ram;
    string processor;
    string motherboard;
public:
    void setMonitor(string pMonitor);
    void setKeyboard(string pKeyboard);
    void setMouse(string pMouse);
    void setSpeaker(string pSpeaker);
    void setRam(string pRam);
    void setProcessor(string pProcessor);
    void setMotherboard(string pMotherboard);
    void showSpecs();
};

void Desktop::setMonitor(string pMonitor){
    monitor = pMonitor;
}
void Desktop::setKeyboard(string pKeyboard){
    keyboard = pKeyboard;
}
void Desktop::setMouse(string pMouse){
    mouse = pMouse;
}
void Desktop::setSpeaker(string pSpeaker){
    speaker = pSpeaker;
}
void Desktop::setRam(string pRam){
    ram = pRam;
}
void Desktop::setProcessor(string pProcessor){
    processor = pProcessor;
}
void Desktop::setMotherboard(string pMotherboard){
    motherboard = pMotherboard;
}
void Desktop::showSpecs(){
    cout<<"----------------------------------------------"<<endl;
    
    cout<<"Monitor: "<<monitor<<endl;
    cout<<"Keyboard: "<<keyboard<<endl;
    cout<<"Mouse: "<<mouse<<endl;
    cout<<"Speaker: "<<speaker<<endl;
    cout<<"Ram: "<<ram<<endl;
    cout<<"Processor: "<<processor<<endl;
    cout<<"Motherboard: "<<motherboard<<endl;
    
    cout<<"----------------------------------------------"<<endl;
}


class DesktopBuilder{
    protected:
        Desktop * desktop;
    public:
        DesktopBuilder(){
            desktop = new Desktop();
        }
        virtual void buildMonitor() = 0;
        virtual void buildKeyboard() = 0;
        virtual void buildMouse() = 0;
        virtual void buildSpeaker() = 0;
        virtual void buildRam() = 0;
        virtual void buildProcessor() = 0;
        virtual void buildMotherboard() = 0;
        virtual Desktop * getDesktop(){
            return desktop;
        }
};

class DellDesktopBuilder: public DesktopBuilder{
    void buildMonitor();
    void buildKeyboard();
    void buildMouse();
    void buildSpeaker();
    void buildRam();
    void buildProcessor();
    void buildMotherboard();
};

void DellDesktopBuilder::buildMonitor(){
    desktop->setMonitor("Dell Monitor");
}
void DellDesktopBuilder::buildKeyboard(){
    desktop->setKeyboard("Dell Keyboard");
}
void DellDesktopBuilder::buildMouse(){
    desktop->setMouse("Dell Mouse");
}
void DellDesktopBuilder::buildSpeaker(){
    desktop->setSpeaker("Dell Speaker");
}
void DellDesktopBuilder::buildRam(){
    desktop->setRam("Dell Ram");
}
void DellDesktopBuilder::buildProcessor(){
    desktop->setProcessor("Dell Processor");
}
void DellDesktopBuilder::buildMotherboard(){
    desktop->setMotherboard("Dell Motherboard");
}


class HPDesktopBuilder: public DesktopBuilder{
    void buildMonitor();
    void buildKeyboard();
    void buildMouse();
    void buildSpeaker();
    void buildRam();
    void buildProcessor();
    void buildMotherboard();
};

void HPDesktopBuilder::buildMonitor(){
    desktop->setMonitor("HP Monitor");
}
void HPDesktopBuilder::buildKeyboard(){
    desktop->setKeyboard("HP Keyboard");
}
void HPDesktopBuilder::buildMouse(){
    desktop->setMouse("HP Mouse");
}
void HPDesktopBuilder::buildSpeaker(){
    desktop->setSpeaker("HP Speaker");
}
void HPDesktopBuilder::buildRam(){
    desktop->setRam("HP Ram");
}
void HPDesktopBuilder::buildProcessor(){
    desktop->setProcessor("HP Processor");
}
void HPDesktopBuilder::buildMotherboard(){
    desktop->setMotherboard("HP Motherboard");
}


class DesktopDirector{
    private:
        DesktopBuilder * desktopBuilder;
    public:
        DesktopDirector(DesktopBuilder * pDesktopBuilder){
            desktopBuilder = pDesktopBuilder;
        }
        Desktop * BuildDesktop(){
            desktopBuilder->buildMonitor();
            desktopBuilder->buildKeyboard();
            desktopBuilder->buildMouse();
            desktopBuilder->buildSpeaker();
            desktopBuilder->buildRam();
            desktopBuilder->buildProcessor();
            desktopBuilder->buildMotherboard();
            return desktopBuilder->getDesktop();
        }
        Desktop * getDesktop(){
            return desktopBuilder->getDesktop();
        }
};


int main(){
    HPDesktopBuilder * hpDesktopBuilder = new HPDesktopBuilder();
    DellDesktopBuilder * dellDesktopBuilder = new DellDesktopBuilder();
    
    DesktopDirector * director1 = new DesktopDirector(hpDesktopBuilder);
    DesktopDirector * director2 = new DesktopDirector(dellDesktopBuilder);
    
    Desktop * desktop1 = director1->BuildDesktop();
    Desktop * desktop2 = director2->BuildDesktop();
    
    desktop1->showSpecs();
    desktop2->showSpecs();
    return 0;
}





