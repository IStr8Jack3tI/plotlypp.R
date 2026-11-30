#include <Rcpp.h>
#include <vector>
#include <plotlypp/figure.hpp>
#include <plotlypp/trace.hpp>
#include <plotlypp/traces/bar.hpp>
#include <plotlypp/traces/scatter.hpp>

using namespace Rcpp;
using namespace plotlypp;

// Basic, bare bones implementation of plot_ly -> plot_lypp using plotlypp
// This is may change in the future, the main objective is really just to generate that plotly JSON
// Fast using Cpp  
// [[Rcpp::export]]
Rcpp::XPtr<plotlypp::Figure> plot_lypp(std::vector<double> x, std::vector<double> y) {
    // Will just make a basic scatter trace for this example
    auto scatter = Scatter()
        .x(x)
        .y(y)
        .mode({ Scatter::Mode::Markers })
        .name(name);
    
    plotlypp::Figure* ptr = new plotlypp::Figure();
    ptr->addTrace(std::move(scatter));
    return Rcpp::XPtr<plotlypp::Figure>(ptr, true);
};

// [[Rcpp::export]]
std::string plotlypp_json(Rcpp::XPtr<plotlypp::Figure> figure) {
    return figure->json().dump();
};
