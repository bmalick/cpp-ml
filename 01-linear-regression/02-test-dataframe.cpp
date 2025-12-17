#include<iostream>
#include<string>

#include "matrix.h"
#include "dataframe.h"
#include "series.h"

int main(){

    Dataframe df1("Real-estate.csv", ',');
    std::cout << "df1 shape:" << df1.get_shape() << std::endl;
    for (auto& c : df1.get_columns()){
        std::cout << c << ", ";
    }
    std::cout << std::endl;
    std::cout << "df1 shape: " << df1.get_shape() << std::endl;
    std::cout << "df1" << std::endl;
    // std::cout << df1 << std::endl;

    std::cout << std::endl;

    std::vector<std::string> columns = {"X1 transaction date", "X2 house age"};
    Dataframe df2("Real-estate.csv", ',', columns);
    std::cout << "df2 columns: " ;
    for (auto& c : df2.get_columns()){
        std::cout << c << ", ";
    }
    std::cout << std::endl;

    std::cout << "df2 shape: " << df2.get_shape() << std::endl;
    std::cout << "df2" << std::endl;
    std::cout << df2 << std::endl;
    std::cout << df2.head() << std::endl;

    // std::unique_ptr<Series> s1 = std::make_unique<Series>;
    Series s1 = df2.extract("X1 transaction date");
    // Series s1;
    // df2.drop_columns("X1 transaction date", &s1);
    // std::cout << "df2" << std::endl;
    // std::cout << df2 << std::endl;
    std::cout << s1 << std::endl;

    std::cout << s1.get_array().transpose().shape() << std::endl;

    return 0;
}
