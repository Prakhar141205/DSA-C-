class Solution {
public:
    vector<int> diffWaysToCompute(string expression) {

        vector<int> results;

        for (int i = 0; i < expression.size(); i++) {

            if (expression[i] == '+' ||
                expression[i] == '-' ||
                expression[i] == '*') {

                string leftExpr = expression.substr(0, i);
                string rightExpr = expression.substr(i + 1);

                vector<int> leftResults = diffWaysToCompute(leftExpr);
                vector<int> rightResults = diffWaysToCompute(rightExpr);

                for (int l : leftResults) {
                    for (int r : rightResults) {

                        if (expression[i] == '+')
                            results.push_back(l + r);

                        else if (expression[i] == '-')
                            results.push_back(l - r);

                        else if (expression[i] == '*')
                            results.push_back(l * r);
                    }
                }
            }
        }

        // Base case: expression contains only a number
        if (results.empty())
            return {stoi(expression)};

        return results;
    }
};

class Solution {
public:
    vector<int> diffWaysToCompute(string expression) {

        // Base case
        bool isNumber = true;

        for (char c : expression) {
            if (c == '+' || c == '-' || c == '*') {
                isNumber = false;
                break;
            }
        }

        if (isNumber)
            return {stoi(expression)};

        vector<int> results;

        for (int i = 0; i < expression.size(); i++) {

            if (expression[i] == '+' ||
                expression[i] == '-' ||
                expression[i] == '*') {

                string leftExpr = expression.substr(0, i);
                string rightExpr = expression.substr(i + 1);

                vector<int> leftResults = diffWaysToCompute(leftExpr);
                vector<int> rightResults = diffWaysToCompute(rightExpr);

                for (int l : leftResults) {
                    for (int r : rightResults) {

                        if (expression[i] == '+')
                            results.push_back(l + r);

                        else if (expression[i] == '-')
                            results.push_back(l - r);

                        else if (expression[i] == '*')
                            results.push_back(l * r);
                    }
                }
            }
        }

        return results;
    }
};
class Solution {
public:
    vector<int> diffWaysToCompute(string expression) {

        // BASE CASE:
        // If the expression contains no operator,
        // it is a single number, so return it as a vector.
        if (expression.find_first_of("+-*") == string::npos)
            return {stoi(expression)};

        vector<int> results;

        // Try every operator as the final operation
        // of the current expression.
        for (int i = 0; i < expression.size(); i++) {

            // Skip characters that are not operators.
            if (expression[i] != '+' &&
                expression[i] != '-' &&
                expression[i] != '*')
                continue;

            // Divide the expression into left and right subexpressions.
            string leftExpr = expression.substr(0, i);
            string rightExpr = expression.substr(i + 1);

            // Recursively calculate all possible results
            // from the left and right subexpressions.
            vector<int> leftResults = diffWaysToCompute(leftExpr);
            vector<int> rightResults = diffWaysToCompute(rightExpr);

            // Combine EVERY possible left result
            // with EVERY possible right result.
            for (int l : leftResults) {
                for (int r : rightResults) {

                    // Apply the operator at the current split.
                    if (expression[i] == '+')
                        results.push_back(l + r);

                    else if (expression[i] == '-')
                        results.push_back(l - r);

                    else if (expression[i] == '*')
                        results.push_back(l * r);
                }
            }
        }

        // Return all possible results of the expression.
        return results;
    }
};