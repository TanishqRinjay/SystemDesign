// Online C++ compiler to run C++ program online
#include <iostream>
using namespace std;

class IButton{
    public:
        virtual void press() = 0;
};

class ITextBox{
    public:
        virtual void showText() = 0;
};

class MacButton : public IButton{
    public:
        void press(){
            cout<<"Mac's button was pressed"<<endl;
        }
};

class MacTextBox : public ITextBox{
    public:
        void showText(){
            cout<<"Printing mac content"<<endl;
        }
};

class WinButton : public IButton{
    public:
        void press(){
            cout<<"Window's button was pressed"<<endl;
        }
};

class WinTextBox : public ITextBox{
    public:
        void showText(){
            cout<<"Printing window's content"<<endl;
        }
};


class IFactory{
    public:
        virtual IButton* createButton() = 0;
        virtual ITextBox* createTextBox() = 0;
};

class MacFactory : public IFactory{
    public:
        IButton* createButton(){
            return new MacButton();
        }
        ITextBox* createTextBox(){
            return new MacTextBox();
        }
};

class WinFactory : public IFactory{
    public:
        IButton* createButton(){
            return new WinButton();
        }
        ITextBox* createTextBox(){
            return new WinTextBox();
        }
};

class GUIAbstractFactory{
    public:
        static IFactory* CreateFactory(string osType){
            if(osType == "windows"){
                return new WinFactory();
            }
            else if(osType == "mac"){
                return new MacFactory();
            }
            // Ideally there should be default factory, fow now we're creating mac as default
            else return new MacFactory();
        }
};


int main() {
    cout<<"Enter your machine type: "<<endl;
    string osType;
    cin>>osType;
    
    IFactory* fact = GUIAbstractFactory::CreateFactory(osType);
    
    IButton* button = fact->createButton();
    button->press();
    
    ITextBox* textBox = fact->createTextBox();
    textBox->showText();
    

    return 0;
}