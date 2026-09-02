#include <stdio.h>

int main(){
	int arr[5] = {10,203,3,20,2};
	int t = 3;
	int p = -1;
	
	for(int i = 0;i<5;i++){
		if(arr[i] == t){
			p = i;
		}
	}
	
	if(p >= 0){
		printf("ELement found in %d",p);
	}
	else printf("Element not found ");
}
