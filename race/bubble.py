# The same steps as bubble.fs, which is based on Gforth's bubble sort benchmark:
# see there for who wrote it.

last = 74755

def shuffle():
    global last
    last = (last * 1309 + 13849) & 65535
    return last

def bubble(numbers):
    n = len(numbers)
    for i in range(1, n):
        for j in range(n - i):
            if numbers[j + 1] > numbers[j]:
                numbers[j], numbers[j + 1] = numbers[j + 1], numbers[j]

for _ in range(5):
    numbers = [shuffle() for _ in range(6000)]
    bubble(numbers)
print(numbers[0], numbers[3000], numbers[5999])
