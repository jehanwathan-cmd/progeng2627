#include <iostream>
#include <string>
#include <vector>


//getting a column is difficult, but since the grid is formatted in string, getting a row is easy
std::string get_col(const std::vector<std::string>& grid, int c){
    std::string out;
    for(int i=0; i<grid.size(); i++){
        out.push_back(grid[i][c]);
    }
    return out;
}

std::string write_line(const std::string& word, int line_size, int place){
    std::string out;
    out.clear();
    if(place == -1) {
        for(int i=0; i<line_size; i++){
            out.push_back('#');
        }
        return out;
    }
    for(int i=0; i<line_size; i++){
        if(i>=place && i<place+word.size()){
            out.push_back(word[i-place]);
        } else{
            out.push_back('#');
        }
    }
    return out;
}

std::string line_compare(const std::vector<std::string>& line_list) {
std::string out = line_list[0];
for(int i=1; i<line_list.size(); i++){
    for(int j=0; j<line_list[0].size(); j++){
        if(line_list[i][j]!='#'){
            out[j] = line_list[i][j];
            //not expecting any overlap of letters in the same line
        }
    }
}
return out;
}

std::string check_line(const std::vector<std::string>& words, const std::string& line, std::vector<std::string>& found_list ) {
    std::string checker;
    std::vector<std::string> memory_correct;
    //records the whole line with '#' for outputting the whole solution line
    //correct_list is used to create the not_found list.
    for(int i=0; i<words.size(); i++){
        for(int j=0; (j+words[i].size())<=line.size(); j++){
            checker.clear();
            for(int k=0; k<words[i].size(); k++){
                checker.push_back(line[j+k]);
            }
            //stores word-sized chunks of line in checker for comparison
            if(words[i]==checker){
               memory_correct.push_back(write_line(words[i], line.size(), j));
               found_list.push_back(words[i]);
               j=line.size()-words[i].size();
               //to get out of loop, no need check other chunks if word is found
            } 
        }
    }
    if(memory_correct.size()==1){
        return memory_correct[0];
    } else if(memory_correct.size()==0){
        return write_line(words[0], line.size(), -1);
    } else{
        return line_compare(memory_correct);
    }
}

void not_founder(const std::vector<std::string>& found_list, const std::vector<std::string>& words, std::vector<std::string>& not_found) {
    int counter =0;
    for(int i=0; i<words.size(); i++){
        counter = 0;
        for(int j=0; j<found_list.size(); j++){
            if(words[i]!=found_list[j]){
                counter++;
            }
        }
        if(counter==found_list.size()){
            not_found.push_back(words[i]);
        }
    }
}

void col_transpose(const std::vector<std::string>& col_list, std::vector<std::string>& compiled_col_sols) {
    std::string row_hold;
    for(int i=0; i<col_list[0].size(); i++){
        row_hold.clear();
        for(int j=0; j<col_list.size(); j++){
            row_hold.push_back(col_list[j][i]);
            //because j is the one increasing down the rows, I call it first, so it relates to columns in the output.
        }
        compiled_col_sols.push_back(row_hold);
    }

}

void big_compare(const std::vector<std::string>& compiled_row_sols, const std::vector<std::string>& compiled_col_sols, std::vector<std::string>& out){
    std::string row_hold;
    for(int i=0; i<compiled_row_sols.size(); i++){
        row_hold.clear();
        for(int j=0; j<compiled_row_sols[0].size(); j++){
            if(compiled_row_sols[i][j] != '#'){
                row_hold.push_back(compiled_row_sols[i][j]);
            } else if(compiled_col_sols[i][j] != '#'){
                row_hold.push_back(compiled_col_sols[i][j]);
            } else{
                row_hold.push_back('#');
            }
        }
        out.push_back(row_hold);
    }
}

void find_words(const std::vector<std::string>& grid, const std::vector<std::string>& words, std::vector<std::string>& solution, std::vector<std::string>& not_found){
    //compiling each row solution into a list:
    std::vector<std::string> compiled_row_sols;
    std::vector<std::string> found_list;
    for(int i=0; i<grid.size(); i++){
        compiled_row_sols.push_back(check_line(words, grid[i], found_list));
    }
    //do the same for columnns:
    std::vector<std::string> col_list;
    for(int i=0; i<grid[0].size(); i++){
        std::string col = get_col(grid, i);
        col_list.push_back(check_line(words, col, found_list));
    }
    //I called it col_list to differentiate it from the comparable output to compiled_row_sols
    //it needs to be compared only after being transposed
    std::vector<std::string> compiled_col_sols;
    col_transpose(col_list, compiled_col_sols);
    //outputting the solution:
    big_compare(compiled_row_sols, compiled_col_sols, solution);
    //comparison to find not found list
    not_founder(found_list, words, not_found);


}

int main(){

    std::vector<std::string> grid = {
        "jerrysdcnfvov",
        "xlentilscifvn",
        "zelordfvdnsdo",
        "dpdcnovfndnjv",
        "fhndkpopsicle",
        "aanfjvsinjvfk",
        "snsdcjkecjdnn",
        "stsdcjnjdckck"
    };

    std::vector<std::string> words = {"elephant", "jerry", "find", "popsicle", "pie", "lentil", "lord", "larry", "apple"};
    std::vector<std::string> solution;
    std::vector<std::string> not_found;

    find_words(grid, words, solution, not_found); 

    std::vector<std::string> expected_solution = {
        "jerry####f###",
        "#lentil##i###",
        "#elord###n###",
        "#p#######d###",
        "#h###popsicle",
        "#a#####i#####",
        "#n#####e#####",
        "#t###########"
    };

    std::vector<std::string> expected_not_found = {"larry", "apple"};

    if( (solution == expected_solution) && (not_found == expected_not_found) ){
        std::cout << "test passed" << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for(int i = 0; i < solution.size(); i++){
        std::cout << solution[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found.size(); i++){
        std::cout << not_found[i] << std::endl;
    }

}
