#include<stdio.h>
int count =0;

int calfuel(int fuel, int consumption, int recharge, int solarbonus, int planet, int totalplanets){
	char ch;
	int consumpt = consumption;
	if(fuel <= 0){
		printf("No Fuel!\n");
		return 1;
	}
	if(planet > totalplanets){
		printf("All planets are visited.\n");
		return 1;
	}
	printf("\nPlanet %d:\ndoes this planet journey contain the gravitaional zone which consumes less fuel?(y/n)\n",planet);
	scanf(" %c",&ch);
	if(ch=='y' || ch == 'Y'){
		consumption -= solarbonus;
		if (consumption < 0) consumption = 0;
        printf("Fuel consumption reduced for this planet. New consumption = %d\n", consumption);
	}
	
	if (fuel< consumption){
		printf("Insufficient fuel to reach the planet %d!\n",planet);
		return 1;
	}
	int remainingfuel = fuel - consumption;
	fuel -= consumption;
	printf("Remaining fuel = %d\n" ,remainingfuel);
	
	count++;
	if(count==4){
		fuel += recharge;
		printf("Fuel recharged.\nNew fuel = %d\n",fuel);
		count =0;
	}
	
	consumption = consumpt;
	return calfuel(fuel, consumption, recharge, solarbonus, planet+1, totalplanets);
}
int main(){
	int fuel, consumption, recharge, solarbonus, totalplanets;
	printf("Enter the initial fuel.\n");
	scanf("%d",&fuel);
	printf("Enter the consumption of fuel per planet journey.\n");
	scanf("%d",&consumption);
	printf("Enter the bonus fuel recharged after every four planets.\n");
	scanf("%d",&recharge);
	printf("Enter the amount of fuel saved in gravitational zones:\n");
	scanf("%d",&solarbonus);
	printf("Enter the number of total planets.\n");
	scanf("%d",&totalplanets);
	
	calfuel(fuel, consumption, recharge, solarbonus, 1, totalplanets);
	return 0;	
}