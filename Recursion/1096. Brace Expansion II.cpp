
class Solution {
public:
    string s;
    int n;
    int idx = 0; // Tracks the current position while parsing the expression.

    /*
        FUNCTION: getUnit()

        Responsibility:
        Processes exactly one unit of the expression.

        A unit can be:
        1. A single alphabet character, e.g. 'a'
        2. A nested brace expression, e.g. {a,b}

        If we encounter '{', we recursively evaluate the expression
        inside the braces using performUnion().

        Otherwise, we simply convert the current character into a string.

        Returns:
        A set of all possible strings represented by this unit.
    */
    set<string> getUnit() {
        set<string> result;

        if (s[idx] == '{') {
            // Skip the opening brace.
            idx++;

            // Recursively evaluate the expression inside the braces.
            result = performUnion();
        }
        else {
            // A single alphabet character represents one possible string.
            result = {string(1, s[idx])};
        }

        // Move past the current unit.
        // For a character, this skips that character.
        // For a brace expression, this skips its closing '}'.
        idx++;

        return result;
    }

    /*
        FUNCTION: performConcat()

        Responsibility:
        Evaluates concatenation of consecutive units.

        Example:
        a{b,c}d

        First unit  : a       -> {"a"}
        Second unit : {b,c}   -> {"b", "c"}
        Third unit  : d       -> {"d"}

        Concatenation:
        {"a"} + {"b", "c"} = {"ab", "ac"}

        {"ab", "ac"} + {"d"} = {"abd", "acd"}

        IMPORTANT:
        Concatenation has higher precedence than union.

        The initial result contains an empty string because:
        "" + "a" = "a"

        This allows the first unit to be processed using the
        same concatenation logic as all subsequent units.
    */
    set<string> performConcat() {

        // Empty string acts as the identity element for concatenation.
        set<string> result = {""};

        // Continue processing while the current character represents
        // another unit (an alphabet character or an opening brace).
        while (idx < n && (s[idx] == '{' || isalpha(s[idx]))) {

            // Evaluate the next unit.
            set<string> temp = getUnit();

            // Stores all possible concatenated combinations.
            set<string> concatResult;

            // Cartesian product:
            // Combine every string from result with every string from temp.
            for (const string& left : result) {
                for (const string& right : temp) {

                    // Concatenate both strings and insert into the set.
                    concatResult.insert(left + right);
                }
            }

            // Update result with the newly generated combinations.
            result = concatResult;
        }

        return result;
    }

    /*
        FUNCTION: performUnion()

        Responsibility:
        Evaluates union operations separated by commas.

        Example:
        {a,b,c}

        performConcat() evaluates each individual expression.

        {"a"} UNION {"b"} UNION {"c"}

        The set automatically:
        1. Removes duplicate strings.
        2. Maintains lexicographical (dictionary) order.

        This function also handles nested union expressions.
    */
    set<string> performUnion() {

        set<string> result;

        while (true) {

            // Evaluate one concatenation expression.
            set<string> temp = performConcat();

            // Insert all generated strings into the final union set.
            result.insert(temp.begin(), temp.end());

            // If a comma exists, move forward and process the next
            // expression in the union.
            if (idx < n && s[idx] == ',') {
                idx++;
            }
            else {
                // No more union expressions remain.
                break;
            }
        }

        return result;
    }

    /*
        FUNCTION: braceExpansionII()

        Main function responsible for:
        1. Initializing the expression.
        2. Initializing the parser index.
        3. Starting recursive parsing using performUnion().
        4. Converting the sorted set into a vector.

        Since set<string> maintains lexicographical order,
        the resulting vector is already sorted and contains no duplicates.
    */
    vector<string> braceExpansionII(string expression) {

        s = expression;
        n = s.length();
        idx = 0;

        // Start parsing from the outermost union expression.
        set<string> st = performUnion();

        // Convert the sorted set into the required vector.
        vector<string> result(st.begin(), st.end());

        return result;
    }
};
