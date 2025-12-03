#include <stdio.h>

int calculateFuel(int fuel, int consumption, int recharge, int solarBonus, int planet, int totalPlanets)
{
    if (fuel <= 0 || planet > totalPlanets)
        return fuel;
    
    fuel = fuel - consumption + recharge;
    if (planet % 4 == 0)
        fuel += solarBonus;
    
    if (fuel < 0)
        fuel = 0;
    
    printf("Planet %d: Fuel Remaining = %d\n", planet, fuel);
    
    return calculateFuel(fuel, consumption, recharge, solarBonus, planet + 1, totalPlanets);
}
int main()
{
    int initialFuel = 1000;
    int fuelConsumption = 120;
    int gravityRecharge = 20;
    int solarRecharge = 50;
    int totalPlanets = 10;
    
    int remainingFuel = calculateFuel(initialFuel, fuelConsumption, gravityRecharge, solarRecharge, 1, totalPlanets);
    
    if (remainingFuel > 0)
        printf("Spacecraft successfully completed its journey with %d fuel remaining.\n", remainingFuel);
    else
        printf("Spacecraft ran out of fuel before completing the journey.\n");
    return 0;
}

