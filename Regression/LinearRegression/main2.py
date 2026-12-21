import src


Model1 = src.LinearModel("set1.txt")
Model1.step()
Model1.train(5000,0.00001)
print(Model1)
