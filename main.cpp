#include<iostream>
#include<vector>
#include<string>
#include <fstream>
#include <sstream>
#include<climits>
#include<algorithm>
#include<cmath>
using namespace std;

struct stockData{
    string date;
    double open;
    double high;
    double low;
    double close;
    double Adjclose;
    long long vol;
};

struct DailyChange {
    string date;
    double percentChange;
};

vector<stockData> loadCSV(string filename){
    vector<stockData> data;
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error: could not open file" << endl;
        return {};  
    }
    string line;
    getline(file, line);
    while(getline(file,line)){
        stringstream ss(line);
        string token;
        stockData record;
        getline(ss, token, ',');  record.date     = token;
        getline(ss, token, ',');  record.open     = stod(token);
        getline(ss, token, ',');  record.high     = stod(token);
        getline(ss, token, ',');  record.low      = stod(token);
        getline(ss, token, ',');  record.close    = stod(token);
        getline(ss, token, ',');  record.Adjclose = stod(token);
        getline(ss, token, ',');  record.vol      = stoll(token);
        data.push_back(record);
    }
    return data;
}

void maxProfit(vector<stockData>& data){
    string buyDate;
    string sellDate;
    double minPrice = data[0].close;
    double profit = 0;
    for(int i=0;i<data.size();i++){
        if(minPrice>data[i].close){
            minPrice = data[i].close;
            buyDate = data[i].date;
        }
        if(profit<data[i].close-minPrice){        //LeetCode 121 concept applied to real data
            profit = data[i].close-minPrice;
            sellDate = data[i].date;
        }
    }
    cout << "Max Profit Analysis" << endl;
    cout << "Buy Date  : " << buyDate << " at Rs" << minPrice << endl;
    cout << "Sell Date : " << sellDate << endl;
    cout << "Profit    : Rs" << profit << endl;
}

vector<DailyChange> computeDailyChanges(vector<stockData>& data){
    vector<DailyChange> Changes;
    for(int i=1;i<data.size();i++){
        DailyChange Change;
        Change.date = data[i].date;
        Change.percentChange = ((data[i].close-data[i-1].close)/data[i-1].close)*100.0;
        Changes.push_back(Change);
    }
    return Changes;
}

vector<DailyChange> topNmovers(vector<DailyChange> Changes, int N){
    sort(Changes.begin(), Changes.end(), [](DailyChange& a, DailyChange& b){
      return abs(a.percentChange) > abs(b.percentChange);                 // Here in sort function
    });                                                            //we are giving the condition on which we have to sort    
    Changes.resize(N);
    return Changes;
}

void volumeSpikeDetector(vector<stockData>& data){
    long long vol = 0; 
    for(int j=0;j<30;j++){
        vol+=data[j].vol;
    }                                             //Here to Reduce the time complexity we have used the sliding window concept
    for(int i=29;i<data.size();i++){
        long long avg = vol/30;
        if(i+1 < data.size()){
            vol -= data[i-29].vol;
            vol += data[i+1].vol;
        }
        if(data[i].vol > 2 * avg){
            cout << "Spike on " << data[i].date << " | Volume: " << data[i].vol << " | 30-day avg: " << avg << endl;
        }
    }
}

void fiftytwoHighLow(vector<stockData>& data){
    string lowDate;
    string highDate;
    double minPrice = data[0].close;
    double maxPrice = data[0].close;
    for(int i=1;i<data.size();i++){
        if(minPrice>data[i].close){
            minPrice = data[i].close;
            lowDate = data[i].date;
        }
        if(maxPrice<data[i].close){
            maxPrice = data[i].close;
            highDate = data[i].date;
        }
    }
    cout << "\n52-Week High/Low:" << endl;
    cout << "High: " << maxPrice << " on " << highDate << endl;
    cout << "Low : " << minPrice << " on " << lowDate << endl;
}

int main(){
    vector<stockData> data = loadCSV("C.csv");
    cout << "Loaded " << data.size() << " records" << endl;
    
    maxProfit(data);
    
    vector<DailyChange> changes = computeDailyChanges(data);
    vector<DailyChange> top5 = topNmovers(changes, 5);
    
    cout << "\nTop 5 Most Volatile Days:" << endl;
    for(int i = 0; i < top5.size(); i++){
        cout << top5[i].date << "  ->  " << top5[i].percentChange << "%" << endl;
    }

    volumeSpikeDetector(data);

    fiftytwoHighLow(data);
    return 0;
}
