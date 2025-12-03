#include<stdio.h>
int calculateFuel(int fuel,int consumption,int recharge,int solarBonus,int planet,int totalPlanets){
	
	if(fuel<=0) {

	return fuel;}
	if(planet>totalPlanets) return fuel;
	if(planet%4==0){
		fuel=fuel +solarBonus;
	}
	if(planet%3==0){
		fuel=fuel+recharge;
	}
//	printf("Planet number: %d Remaining fuel: %d\n",planet,fuel);
	fuel=fuel-consumption;
	
printf("Planet number: %d Remaining fuel: %d\n",planet,fuel);
int ans=calculateFuel(fuel,consumption,recharge,solarBonus,planet+1,totalPlanets);

return ans;}

int main(){
	int fuel,consumption,recharge,solarBonus,totalPlanets;

	printf("Enter fuel: ");
	scanf("%d",&fuel);
	printf("Enter consumption: ");
	scanf("%d",&consumption);
	printf("Enter recharge: ");
	scanf("%d",&recharge);
	printf("Enter solar bonus: ");
	scanf("%d",&solarBonus);

	printf("Enter total planets: ");
	scanf("%d",&totalPlanets);
int ans=	calculateFuel(fuel,consumption,recharge,solarBonus,1,totalPlanets);
if(ans<=0){
	printf("fuel ended");
}
else{
	printf("fuel left: %d",ans);
}
return 0;}