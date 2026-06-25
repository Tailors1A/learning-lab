#include<iostream>
#include<vector>
#include<numeric>

int main(){
	std::vector<int> nums{1,2,3,4,5};
	int sum = std::accumulate(nums.begin(), nums.end(), 0);

	std::cout << "Compiler test passed." << std::endl;
	std::cout << "Sum = " << sum <<std::endl;
	return 0;

}
