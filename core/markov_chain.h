//
// Created by Artour on 29.01.2023.
//

#ifndef HYBRID_SOLVER_MARKOV_CHAIN_H
#define HYBRID_SOLVER_MARKOV_CHAIN_H

#include <Eigen/Dense>
#include <utility>

namespace core {

class MarkovChain {
public:
    explicit MarkovChain(std::string name) : _name(std::move(name)) {};
    void add_state(const std::string name, std::string type) {
        _order[name] = _transition.rows();
        _types[name] = std::move(type);
        _transition.conservativeResize(_transition.rows() + 1, _transition.cols() + 1);
    }
    void add_edge(std::string& from, std::string& to, double prob, std::string link) {
        int order_from = _order[from];
        int order_to = _order[to];
        _transition(order_from, order_to) = prob;
    }
    std::tuple<Eigen::MatrixXd, Eigen::MatrixXd> canonical_form() {
        std::cout << _transition << std::endl;
        Eigen::MatrixXd Q = _transition, R = _transition;
        int removed_Q = 0, removed_R_rows = 0, removed_R_cols = 0;

        for (auto& it: _types) {
            if (it.second == "transient") {
                remove_column(R, _order[it.first] - removed_R_cols);
                removed_R_cols++;
            } else if (it.second == "absorbing") {
                remove_row(Q, _order[it.first] - removed_Q);
                remove_column(Q, _order[it.first] - removed_Q);
                remove_row(R, _order[it.first] - removed_R_rows);
                removed_R_rows++;
                removed_Q++;
            }
        }
        std::cout << Q << std::endl;
        std::cout << R << std::endl;
        return std::tie(Q, R);
    }
private:
    void remove_row(Eigen::MatrixXd& matrix, unsigned int rowToRemove)
    {
        unsigned int numRows = matrix.rows()-1;
        unsigned int numCols = matrix.cols();

        if( rowToRemove < numRows )
            matrix.block(rowToRemove,0,numRows-rowToRemove,numCols) = matrix.block(rowToRemove+1,0,numRows-rowToRemove,numCols);

        matrix.conservativeResize(numRows,numCols);
    }

    void remove_column(Eigen::MatrixXd& matrix, unsigned int colToRemove)
    {
        unsigned int numRows = matrix.rows();
        unsigned int numCols = matrix.cols()-1;

        if( colToRemove < numCols )
            matrix.block(0,colToRemove,numRows,numCols-colToRemove) = matrix.block(0,colToRemove+1,numRows,numCols-colToRemove);

        matrix.conservativeResize(numRows,numCols);
    }
private:
    Eigen::MatrixXd _transition;
    std::string _name;
    std::unordered_map<std::string, std::string> _types;
    std::unordered_map<std::string, int> _order;
};

} // core

#endif //HYBRID_SOLVER_MARKOV_CHAIN_H