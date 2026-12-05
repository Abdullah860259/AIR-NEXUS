import sys  # import external library

N = int(input("Enter the number of Elements: "))  # taking input for the number of elements from the user
elements = input("Enter the Elements: ").split()  # taking the particular elements from the user
size = len(elements)  # tells the number of elements known as length/size of the elements

if size != N:  # condition using if whether size of entered elements is equal to the number of elements
    print("Error: Number of elements does not match the specified count.")  # if the condition fails so this will be displayed
    sys.exit(1)  # if input is wrong so it will exit

data = {}  # dictionary created to store elements

for element in elements:  # for loop working where it is checking each and every number entered that it is repeating or not
    ele = int(element)
    if ele in data:
        data[ele] += 1  # if else condition
    else:
        data[ele] = 1  # if nothing works so it will be executed

print()  # if the valid condition gets right so the dictionary created will be printed
print("Data Dictionary:", data)
print()  # adding newline

highest_frequency = max(data.values())  # to make our second task work, finding the number of times the element with highest value has appeared
# using list comprehension to find all elements with the highest frequency
highest_frequency_elements = [key for key, value in data.items() if value == highest_frequency]  # finding elements with highest frequency
lowest_num_in_highest_frequency = min(highest_frequency_elements)  # if there are two numbers with same frequency, the one with smallest value is selected
distinct_elements = len(data)  # counting the distinct elements

print("Lowest Number with Highest Frequency:", lowest_num_in_highest_frequency)  # outputting Lowest Number with Highest Frequency
print("Highest Frequency:", highest_frequency)  # outputting Highest Frequency
print("Number of Distinct Elements:", distinct_elements)  # outputting Number of Distinct Elements
