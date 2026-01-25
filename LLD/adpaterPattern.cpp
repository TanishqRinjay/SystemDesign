// Online C++ compiler to run C++ program online
#include <iostream>
#include <bits/stdc++.h>
using namespace std;

class XMLData{
  string xmlData;
  public:
      XMLData(string pXmlData){
        xmlData = pXmlData;
      }
      string getXmlData(){
          return xmlData;
      }
};

class DataAnalyticsTool{
    string jsonData;
    public:
        DataAnalyticsTool() {};
        DataAnalyticsTool(string pJsonData){
            jsonData = pJsonData;
        }
        virtual void analyseData(){
            cout<<"Analysing data: "<<jsonData<<endl;
        }
};

class Adapter : public DataAnalyticsTool{
    XMLData* xmlData;
  public:
    Adapter(XMLData* pXmlData){
        xmlData = pXmlData;
    }
    void analyseData() override{
        cout<<"Converting XML data "<<xmlData->getXmlData()<<" to JSON data"<<endl;
        cout<<"Analysing the converted JSON data"<<endl;
    }
    
};

class Client{
  public:
    void processData(DataAnalyticsTool* tool){
        tool->analyseData();
    }
};


int main() {
    XMLData* xmlData = new XMLData("This is a sample xml data");
    
    // The problem here is that we dont have the jsonData, we got the XML
    // data created from the XMLData object
    
    // DataAnalyticsTool* tool = new DataAnalyticsTool(json);
    
    // SO to overcome this we need to have a Adapter
    DataAnalyticsTool* tool = new Adapter(xmlData);
    
    Client* client = new Client;
    
    client->processData(tool);

    return 0;
}