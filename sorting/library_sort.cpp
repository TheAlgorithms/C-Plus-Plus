#include <algorithm>
#include <array>
#include <iostream>
#include <vector>

void librarySort(int *index, int n) {
    int lib_size = 1, index_pos = 1;
    bool target_lib = false;

    std::vector<int> gaps(n + 1);
    std::vector<bool> numbered(n + 1, false);
    std::array<std::vector<int>, 2> library = {std::vector<int>(n),
                                               std::vector<int>(n)};

    library[target_lib][0] = index[0];

    while (index_pos < n) {
        // binary search
        auto insert = static_cast<int>(std::distance(
            library[target_lib].begin(),
            std::lower_bound(library[target_lib].begin(),
                             library[target_lib].begin() + lib_size,
                             index[index_pos])));

        // if there is no gap to insert a new index ...

        if (numbered[insert]) {
            int prov_size = 0;
            bool next_target_lib = !target_lib;

            // update library and clear gaps

            for (int i = 0; i <= n; i++) {
                if (numbered[i]) {
                    library[next_target_lib][prov_size] = gaps[i];
                    prov_size++;
                    numbered[i] = false;
                }

                if (i <= lib_size) {
                    library[next_target_lib][prov_size] =
                        library[target_lib][i];
                    prov_size++;
                }
            }

            target_lib = next_target_lib;
            lib_size = prov_size - 1;
        } else {
            numbered[insert] = true;
            gaps[insert] = index[index_pos];
            index_pos++;
        }
    }

    int index_pos_for_output = 0;
    for (int i = 0; index_pos_for_output < n; i++) {
        if (numbered[i]) {
            // std::cout << gaps[i] << '\n';
            index[index_pos_for_output] = gaps[i];
            index_pos_for_output++;
        }

        if (i < lib_size) {
            // std::cout << library[target_lib][i] << '\n';
            index[index_pos_for_output] = library[target_lib][i];
            index_pos_for_output++;
        }
    }
}

int main() {
    // ---example--
    std::array<int, 11> index_ex = {-6, 5, 9, 1, 9, 1, 0, 1, -8, 4, -12};
    int n_ex = static_cast<int>(index_ex.size());

    librarySort(index_ex.data(), n_ex);
    std::cout << "sorted array :\n";
    for (int i = 0; i < n_ex; i++) std::cout << index_ex[i] << " ";
    std::cout << "\n";

    /* --output--
    sorted array :
    -12 -8 -6 0 1 1 1 4 5 9 9
    */
}
