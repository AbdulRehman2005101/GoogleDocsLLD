#include<iostream>
#include<string>
#include<fstream>
#include<vector>

using namespace std;

class DocumentElement{
private:
    string element;
public:
    DocumentElement(string _element){
        this->element=_element;
    }
    DocumentElement(){
        this->element="";
    }
    void setelement(string _element){
        this->element=_element;
    }
    string getelement(){
        return element;
    }
    virtual string render()=0;
};

class Text:public DocumentElement{
public:
    Text(string _element):DocumentElement(_element){}
    string render()override{
        return getelement();
    }
};

class Image:public DocumentElement{
public:
    Image(string _element):DocumentElement(_element){}
    string render()override{
        return ("Image: ["+getelement()+"]");
    }
};

class Endline :public DocumentElement{
public:
    Endline():DocumentElement(){}
    string render()override{
        return "\n";
    }
};

class Tab :public DocumentElement{
public:
    Tab():DocumentElement(){}
    string render()override{
        return "\t";
    }
};

class Persistance{
public:
    virtual void save(string data)=0;
};

class SaveDb: public Persistance{
public:
    void save(string data)override{
        cout<<"Saved to Database";
    }
};

class SaveFs: public Persistance{
public:
    void save(string data)override{
        cout<<"Saved to file";
    }
};


class Document{
private:
    vector<DocumentElement*>DocumentElements;
public:
    void addelement(DocumentElement* element){
        DocumentElements.push_back(element);
    }
    string render(){
        string result;
        for(int i=0;i<DocumentElements.size();i++){
            result+=DocumentElements[i]->render();
        }
        return result;
    }
};

class DocumentEditor{
private:
    Document*Doc;
    Persistance*Storage;
    string data;
public:
    DocumentEditor(Document* D, Persistance* P):Doc(D),Storage(P){}

    void addtext(string s){
        Doc->addelement(new Text(s));
    }
    void addImage(string imagePath) {
        Doc->addelement(new Image(imagePath));
    }

    void addNewLine() {
        Doc->addelement(new Endline());
    }

    void addTabSpace() {
        Doc->addelement(new Tab());
    }

    void render(){
        data=Doc->render();
    }

    void print(){
        cout<<data;
    }

    void savedata(){
        Storage->save(data);
    }

};


int main() {
    // Create a Document
    Document doc;

    // Choose persistence (could be SaveDb or SaveFs)
    SaveFs fileSaver;

    // Editor works with both Document and Persistance
    DocumentEditor editor(&doc, &fileSaver);

    // Add some elements
    editor.addtext("Hello");
    editor.addTabSpace();
    editor.addtext("World!");
    editor.addNewLine();
    editor.addImage("flower.png");

    // Render and print
    editor.render();
    editor.print();

    cout << "\n--- Saving Document ---\n";
    editor.savedata();

    return 0;
}
