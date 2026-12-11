class Motor:
    def __init__(self, power_output, use_class,brand =None):
        self.brand = brand
        self.power_output = power_output
        self.use_class = use_class
        self.state = False
    
    def turn_on(self) -> None:
        if self.state:
            print("Already ON")
        else:
            self.state = True
            print("Turned ON now")

    def turn_off(self) -> None:
        if self.state:
            self.state = False
            print("Turned OFF now")
        else:
            print("Already OFF")

    def __add__(self, other) -> Motor :
        if(self.use_class == other.use_class):
            print("COUPLING THE MOTORS!")
            return Motor(
            brand = self.brand + " coupled with " + other.brand,
            power_output = self.power_output+other.power_output,
            use_class = self.use_class
            )
        else:
            print("intcompatible types")
            return self

class Fan(Motor):
    def __init__ (self, power_output, max_speed, brand=None):
        super().__init__(power_output, "Commercial", brand) 
        self.max_speed = max_speed
        self.curr_speed = 0

    def incr_speed(self) -> None:
        if(self.curr_speed == self.max_speed):
            print('Max Speed reached')
        else:
            self.max_speed = self.max_speed+1
    
    def decr_speed(self) -> None:
        if(self.curr_speed==0):
            print('Lowest Speed Reached')
        else:
            self.curr_speed = self.curr_speed-1

class WaterPump(Motor):
    def __init__ (self, power_output,brand=None):
        super().__init__(power_output, "Commercial", brand)

class Pump(Motor):
    def __init__ (self, power_output, brand=None):
        super().__init__(power_output, "Industrial", brand)

class JetEngine(Motor):
    def __init__ (self, power_output, brand=None):
        super().__init__(power_output, "Industrial", brand)


class Rotor(Motor):
    def __init__ (self, power_output, brand=None):
        super().__init__(power_output, "Commercial", brand)





pankha = Fan(30, 5, "Casio")
dusra_pankha = Fan(50, 5, "Logitech")

print(pankha.curr_speed)
print(pankha.max_speed)
print(pankha.brand)

pankha.incr_speed()
pankha.incr_speed()
print(pankha.curr_speed)
print(dusra_pankha.brand)


