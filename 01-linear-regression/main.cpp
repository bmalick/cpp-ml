#include<iostream>
#include<iomanip>

#include "matrix.h"
#include "dataframe.h"
#include "series.h"

int main(){

    Dataframe df("Real-estate.csv", ',');
    Matrix df_shape = df.get_shape();

    std::cout << std::endl << "Dataframe shape:" << df_shape << std::endl;
    std::cout << "Columns:" << std::endl;

    for (auto& c : df.get_columns()){
        std::cout << std::right << std::setw(40) << c << std::endl;
    }

    std::cout << "Dataframe:" << std::endl;
    std::cout << df.head() << std::endl << std::endl;

    df.drop_columns("No");
    std::cout << df.head() << std::endl << std::endl;

    std::cout << "New columns:" << std::endl;
    for (auto& c : df.get_columns()){
        std::cout << std::right << std::setw(40) << c << std::endl;
    }

    auto data = df.get_data();

    for (auto& s: data){
        std::cout << s << std::endl;
    }

    Matrix X = data[0].get_array();
    Matrix y = data[data.size()-1].get_array().transpose();

    for (size_t i{1}; i<data.size()-1; i++){
        X = X.concat(data[i].get_array(),1);
    }
    X = X.transpose();


    // Matrix X(8,3, {1,1,6, 2,1,8, 3,2,13, 4,3,18, 5,3,20, 6,4,25, 7,5,30, 8,5,32});
    // Matrix y = X.get_col(2);
    // X = X.slice({0,7},{0,1});

    std::cout << "X shape:" << X.shape() << std::endl;
    std::cout << "y shape:" << y.shape() << std::endl;

    Matrix w_ols = (X.transpose().mult(X).inverse().mult(X.transpose())).mult(y);
    std::cout << "w_ols shape: " << w_ols.shape() << std::endl;

    Matrix y_hat = X.mult(w_ols);
    std::cout << "y_hat shape: " << y_hat.shape() << std::endl;

    std::cout << "w_ols:" << std::endl << w_ols << std::endl;

    double y_mean = y.mean();

    double residual_error = 1 - (y - y_hat).pow(2).sum() / (y - y_mean).pow(2).sum() ;
    std::cout << "R_square: " << residual_error << std::endl;




    return 0;
}



