import sys

N = int(input("Enter the number of Elements: "))
elements = input("Enter the Elements: ").split()
size = len(elements)

if(size != N):
    print("Error: Number of elements does not match the specified count.")
    sys.exit(1)

data = {}

for element in elements:
    ele = int(element)
    if ele in data:
        data[ele] += 1
    else:
        data[ele] = 1

print()
print("Data Dictionary:", data)
print()

highest_frequency = max(data.values())
#using list comprehension to find all elements with the highest frequency
highest_frequency_elements = [key for key, value in data.items() if value == highest_frequency]
lowest_num_in_highest_frequency = min(highest_frequency_elements)
distinct_elements = len(data)



print("Lowest Number with Highest Frequency:", lowest_num_in_highest_frequency)
print("Highest Frequency:", highest_frequency)
print("Number of Distinct Elements:", distinct_elements)