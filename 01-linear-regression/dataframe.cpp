#include <sstream>
#include <string>
#include <iomanip>
#include <algorithm>
#include <stdexcept>

#include "dataframe.h"
#include "series.h"

Dataframe::Dataframe(){}

Dataframe::~Dataframe(){}

Dataframe::Dataframe(const Dataframe& source)
    : m_fname(source.m_fname),
      m_num_rows(source.m_num_rows),
      MAX_LINES_PRINT(source.MAX_LINES_PRINT),
      m_columns(source.m_columns),
      data(source.data),
      best_indent(source.best_indent),
      INDENT(source.INDENT)
{}


Dataframe& Dataframe::operator=(const Dataframe& source){
    if(this != &source){
        m_fname = source.m_fname;
        m_del = source.m_del;
        m_num_rows = source.m_num_rows;
        m_columns = source.m_columns;
        data = source.data;
        best_indent = source.best_indent;
    }
    return *this;

}


Dataframe::Dataframe(std::string fname, char del) : m_fname(fname), m_del(del) {
    read();
    find_best_indent();
}

Dataframe::Dataframe(std::string fname, char del, std::vector<std::string> columns) : m_fname(fname), m_del(del) {
    read();
    bool verified_columns = verify_columns(columns);
    std::vector<std::string> cols_to_drop;
    if (verified_columns){
        for (auto& c : m_columns){
            if (std::find(columns.begin(), columns.end(), c) == columns.end()){
                cols_to_drop.push_back(c);
            }
        }
    } else {
        throw std::invalid_argument("Columns are invalid.");
    }
    drop_columns(cols_to_drop);
    find_best_indent();

}

bool Dataframe::verify_columns(std::vector<std::string>& columns) const {
    for (auto& c : columns){
        if (std::find(m_columns.begin(), m_columns.end(), c) == m_columns.end())
            return false;
    }
    return true;
}

std::vector<std::string> Dataframe::split(const std::string& line, char del){
    std::vector<std::string> tokens;
    std::string token;
    std::stringstream ss(line);
    while (std::getline(ss, token, del)){
        tokens.push_back(token);
    }
    return tokens;

}

void Dataframe::read(){
    std::ifstream infile {m_fname};
    std::string line;

    std::getline(infile, line);
    std::vector<std::string> columns=split(line,m_del);
    data.resize(columns.size());
    for (size_t i{0}; i<columns.size(); i++){
        data[i].m_name = columns[i];
    }

    while (std::getline(infile, line)){
        std::vector<std::string> tokens=split(line,m_del);
        for (size_t i{0}; i<tokens.size(); i++){
            data[i].m_data.push_back(tokens[i]);
        }
        m_num_rows++;
    }
    m_columns = columns;
    for (auto& s : data){
        s.convert2double();
    }

}

void Dataframe::find_best_indent(){
    for (auto& c: m_columns){
        if (c.size() > best_indent)
            best_indent = c.size();
    }
    best_indent += INDENT;
}


std::ostream& operator<<(std::ostream& out, const Dataframe& df){
    // out << std::right << std::setw(df.best_indent) << "Index";
    out << std::right << std::setw(df.best_indent) << "";
    for (auto& c : df.m_columns){
        out << std::right << std::setw(df.best_indent) << c;
    }
    out << std::endl;
    for (size_t i{0}; i<df.m_num_rows; i++){
        if ((i < 5) || (i>df.m_num_rows-df.MAX_LINES_PRINT+6)){
            out << std::right<< std::setw(df.best_indent) << i;
            for (size_t j{0}; j<df.m_columns.size(); j++){
                out << std::right<< std::setw(df.best_indent) << df.data[j].m_data[i];
            }
            out << std::endl;
        }
        if (i==6){
            for (size_t j{0}; j<df.m_columns.size()+1; j++){
                out << std::right<< std::setw(df.best_indent) << "...";
            }
            out << std::endl;
        }
    }
    return out;

}

void Dataframe::drop_columns(const std::string column){
    for (size_t i{0}; i<m_columns.size(); i++){
        if (m_columns[i]==column){
            m_columns.erase(m_columns.begin()+i);
            data.erase(data.begin()+i);
        }
    }
    return;
}

void Dataframe::drop_columns(const std::vector<std::string> columns){
    for (size_t i{0}; i<m_columns.size();){
        if (std::find(columns.begin(), columns.end(), m_columns[i]) != columns.end()){
            m_columns.erase(m_columns.begin()+i);
            data.erase(data.begin()+i);
        } else {i++;}
    }
    return;
}

Series Dataframe::extract(const std::string column){
    Series extracted;
    for (size_t i{0}; i<m_columns.size(); i++){
        if (m_columns[i]==column){
            extracted = std::move(data[i]);
            break;
        }
    }
    return extracted;
}


std::vector<Series> Dataframe::extract(const std::vector<std::string> columns){
    std::vector<Series> extracted;
    for (size_t i{0}; i<m_columns.size();){
        if (std::find(columns.begin(), columns.end(), m_columns[i]) != columns.end()){
            extracted.push_back(std::move(data[i]));
        } else {i++;}
    }
    return extracted;
}

Matrix Dataframe::get_shape(){
    Matrix shape(std::vector<size_t> {m_num_rows, m_columns.size()});
    return shape;
}


Dataframe Dataframe::head(int num_rows){
    Dataframe df(*this);
    for (size_t i{0}; i<df.m_columns.size(); i++){
        size_t n = std::min<size_t>(num_rows, df.data[i].m_data.size());
        df.data[i].m_data.erase(df.data[i].m_data.begin() + n, df.data[i].m_data.end());
    }
    df.m_num_rows = std::min<size_t>(num_rows, m_num_rows);
    return df;
}

std::vector<std::string> Dataframe::get_columns(){
    return m_columns;
}

std::vector<Series> Dataframe::get_data() {
    size_t num_cols = get_shape()(0,1);
    std::vector<Series> res(num_cols);
    for (size_t i{0}; i<num_cols;i++){
        res[i] = this->extract(m_columns[i]);
    }
    return res;
}

