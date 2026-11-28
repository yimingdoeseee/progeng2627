#include <iostream>
#include <string>
#include <vector>

void generate_empty_solution(std::vector<std::string> grid, std::vector<std::string>& solution){
    for(int i = 0; i < grid.size(); i++){
        solution.push_back(std::string(grid[0].size(), '#'));
    }
}

void copy_word_into_row(std::vector<std::string> grid, std::vector<std::string> words, std::vector<std::string>& solution, int words_index, int grid_index, int element_index){
    for(int i = 0; i < words[words_index].size(); i++){
        solution[grid_index][element_index] = words[words_index][i];
        element_index = element_index + 1;
    }
}

void copy_word_into_col(std::vector<std::string> grid, std::vector<std::string> words, std::vector<std::string>& solution, int words_index, int row_index, int grid_col){
    for(int i = 0; i < words[words_index].size(); i++){
        solution[row_index][grid_col] = words[words_index][i];
        row_index = row_index + 1;
    }
}

void search_by_row(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
){
    // this loop cycles through each word to find in the words vector
    for(int words_index = 0; words_index < words.size(); words_index++){

        // this loop cycles through each row of grid
        for(int grid_index = 0; grid_index < grid.size(); grid_index++){

            // this loop cycles through each character in each element of grid
            for(int element_index = 0; element_index < grid[grid_index].size(); element_index++){
                bool word_started = false;
                int start_index = -1;
                int end_index = -1;
                // check if we have found the start of a word by first character
                if(words[words_index][0] == grid[grid_index][element_index]){
                    word_started = true;
                    // if we have found a matching starting character, we begin a search
                    start_index = element_index;
                    end_index = start_index + words[words_index].size() - 1;
                    // now cycle through the next few characters in the grid row to check if a word exists
                    // but first, check bounds
                    if (end_index < grid[grid_index].size()){
                        int words_char = 0;
                        while (word_started == true){
                            if(words[words_index][words_char] != grid[grid_index][start_index]){
                                // this breaks the while loop if the pattern stops
                                word_started = false;
                            }
                            else if(start_index == end_index){
                                // we only get to here if we have found a full word
                                word_started = false;
                                copy_word_into_row(grid, words, solution, words_index, grid_index, element_index);
                                for(int i = 0; i < not_found.size(); i++){
                                    // delete the found word from not found
                                    if(words[words_index] == not_found[i]){
                                        not_found.erase(not_found.begin() + i);
                                        i = i - 1;
                                    }
                                }
                            }
                            start_index = start_index + 1;
                            words_char = words_char + 1;
                        }
                    }
                }
            }
        }
    }
}

void search_by_column(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
){
    // this loop cycles through each word to find in the words vector
    for(int words_index = 0; words_index < words.size(); words_index++){

        // this loop cycles through each column of grid
        for(int grid_col = 0; grid_col < grid[0].size(); grid_col++){

            // this loop cycles through the same indexed character in each row of grid (downwards)
            for(int row_index = 0; row_index < grid.size(); row_index++){
                bool word_started = false;
                int start_index = -1;
                int end_index = -1;
                // check if we have found the start of a word by first character
                if(words[words_index][0] == grid[row_index][grid_col]){
                    word_started = true;
                    // if we have found a matching starting character, we begin a search
                    start_index = row_index;
                    end_index = start_index + words[words_index].size() - 1;
                    // now cycle through the next few characters in the grid row to check if a word exists
                    // but first, check bounds
                    if (end_index < grid.size()){
                        int words_char = 0;
                        while (word_started == true){
                            if(words[words_index][words_char] != grid[start_index][grid_col]){
                                // this breaks the while loop if the pattern stops
                                word_started = false;
                            }
                            else if(start_index == end_index){
                                // we only get to here if we have found a full word
                                word_started = false;
                                copy_word_into_col(grid, words, solution, words_index, row_index, grid_col);
                                for(int i = 0; i < not_found.size(); i++){
                                    // delete the found word from not found
                                    if(words[words_index] == not_found[i]){
                                        not_found.erase(not_found.begin() + i);
                                        i = i - 1;
                                    }
                                }
                            }
                            start_index = start_index + 1;
                            words_char = words_char + 1;
                        }
                    }
                }
            }
        }
    }
}

void find_words(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
){
    // initially set not_found equal to the words vector, and we manually erase as we find each word
    not_found = words;
    generate_empty_solution(grid, solution);
    search_by_row(grid, words, solution, not_found);
    search_by_column(grid, words, solution, not_found);
}



int main(){

    std::vector<std::string> grid = {
        "xappleg",
        "dzeazkg",
        "zwazzbx",
        "dxnqzoy",
        "qyueytp",
        "pythtyg"
    };

    std::vector<std::string> words = {"peanut", "bot", "mango", "apple", "cinnamon"};
    std::vector<std::string> solution;
    std::vector<std::string> not_found;

    find_words(grid, words, solution, not_found); 

    std::vector<std::string> expected_solution = {
        "#apple#",
        "##e####",
        "##a##b#",
        "##n##o#",
        "##u##t#",
        "##t####"
    };

    std::vector<std::string> expected_not_found = {"mango", "cinnamon"};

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