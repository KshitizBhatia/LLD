#include<iostream>
#include<bits/stdc++.h>

using namespace std;


// abstract for document
class documentElement
{
    public:
    virtual string render() = 0;
};


// concrete for text element
class TextElement : public documentElement
{
    private:
    string text;

    public:
    TextElement(string text)
    {
        this->text = text;
    }
    string render() override
    {
        return text;
    }
};

class ImageElement : public documentElement
{
    private:
    string imagePath;

    public:
    ImageElement(string path)
    {
        this->imagePath = path;
    }
    string render() override
    {
        return "[image : " + imagePath + "]";
    }
};
 
class TabSpaceElement : public documentElement
{
    public:
    string render() override
    {
        return "\t";
    }
};

class NewLineElement : public documentElement
{
    public:
    string render() override
    {
        return "\n";
    }
};

// Document class responsible for holding collection of elememsts
class document
{
    private:
    vector<documentElement*> documentElements;
    public:
    void addElement(documentElement *element)
    {
        documentElements.push_back(element);
    }

    string render()
    {
        string result;

        for( auto element : documentElements)
        {
            result += element->render();
        }
        return result;
    }
};

// storage class
class Persistence
{
    public:
    virtual void save(string data)= 0;
};

class fileStorage : public Persistence
{
    public:
    void save( string data)
    {
        ofstream outfile("document.txt");
        if( outfile)
        {
            outfile <<data;
            outfile.close();
            cout<<"\n Data saved to document.txt"<<endl;
        }
        else
        {
            cout<<"\n [ERROR] : Cannot open file";
        }
    }
};

class dbStorage : public Persistence
{
    public:
    void save( string data)
    {
        cout<<"\nSaved to DB" << endl;
    }
};

class DocumentEditor
{
    private:
    document *doc;
    Persistence *storage;
    string renderDocument;

    public:
    DocumentEditor(document* document, Persistence* storage)
    {
        this->doc = document;
        this->storage = storage;
    }
    void addText(string text)
    {
        doc->addElement(new TextElement(text));
    }
    void addImage(string imagePath)
    {
        doc->addElement(new ImageElement(imagePath));
    }
    string renderDoc()
    {   
        if(renderDocument.empty())
        {
            renderDocument = doc->render();
        }
        return renderDocument;
    }

    void addTabSpace() {
        doc->addElement(new TabSpaceElement());
    }

    // Adds a new line to the document.
    void addNewLine() {
        doc->addElement(new NewLineElement());
    }
    void save()
    {
        storage->save(renderDoc());
    }
};



int main()
{
    document* doc1 = new document();
    Persistence* persistence = new fileStorage();

    DocumentEditor* editor = new DocumentEditor(doc1, persistence);

    // Simulate a client using the editor with common text formatting features.
    editor->addText("Hello, world!");
    editor->addNewLine();
    editor->addText("This is a real-world document editor example.");
    editor->addNewLine();
    editor->addTabSpace();
    editor->addText("Indented text after a tab space.");
    editor->addNewLine();
    editor->addImage("picture.jpg");

    // Render and display the final document.
    cout << editor->renderDoc() << endl;

    editor->save();

    return 0;
}
