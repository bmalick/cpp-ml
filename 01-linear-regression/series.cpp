#include<iostream>
#include<iomanip>

#include "series.h"

Series::Series(){}

Series::~Series(){}


Series::Series(std::vector<std::string> data) : m_data(data) {}

std::ostream& operator<<(std::ostream& out, const Series& values) {
    out << std::right<< std::setw(values.m_name.length()) << values.m_name << std::endl;
    for (size_t i{0}; i<values.m_data.size(); i++){
        if ((i < 5) || (i>values.m_data.size()-values.MAX_LINES_PRINT+6)){
            out << std::right << std::setw(values.m_name.length()) << values.m_data[i] << std::endl;
        }
        if (i==6){
            out << std::right<< std::setw(values.m_name.length()) << "..." << std::endl;
        }
    }
    return out;

}


Series::Series(const Series& source) :
    MAX_LINES_PRINT(source.MAX_LINES_PRINT),
    m_name(source.m_name), m_data(source.m_data),
    array(source.array)
{}


Series& Series::operator=(const Series& source){
    if (this != &source){
        m_data = source.m_data;
        array = source.array;
        m_name = source.m_name;
    }
    return *this;
}


void Series::convert2double(){
    std::vector<double> data_double;
    for (auto& c : m_data){
        data_double.push_back(std::stod(c));
    }
    array = Matrix(data_double);
    return;

}

Matrix Series::get_array() {return array;}

