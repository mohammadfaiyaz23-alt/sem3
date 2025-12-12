'''                 PRN : 123B1B192
                    Name : Mohammad Faiyaz
                    Batch : C3'''


'''ADDING ELEMENTS IN LIST'''

my_list = [1, 2, 3]
my_list.append(4)
print("After append:", my_list) 
my_list.insert(1, 10)  
print("After insert:", my_list)
my_list.extend([5, 6, 7])
print("After extend:", my_list)

'''BASICS OPERATIONS ON LIST'''

print("Length of list:", len(my_list))
print("Max element:", max(my_list))
print("Min element:", min(my_list))
print("Sum of elements:", sum(my_list))

'''REMOVING ELEMENTS FROM LIST'''

my_list.remove(3)
print("After remove:", my_list) 
popped_element = my_list.pop(1)
print("After pop:", my_list) 
print("Popped element:", popped_element) 
my_list.clear()
print("After clear:", my_list)

'''SLICING IN LIST'''


my_list2 = [0, 1, 2, 3, 4, 5, 6, 7, 8, 9]
sub_list = my_list2[2:6]
print("Slice from index 2 to 5:", sub_list)
sub_list = my_list2[1:8:2]
print("Slice with step of 2:", sub_list)
print("From start to index 4:", my_list2[:5])
print("From index 5 to end:", my_list2[5:])
print("Last 3 elements:", my_list2[-3:])


squares = [x**2 for x in range(10)]
print("Squares:", squares)  # [0, 1, 4, 9, 16, 25, 36, 49, 64, 81]

even_squares = [x**2 for x in range(10) if x % 2 == 0]
print("Even squares:", even_squares)  # [0, 4, 16, 36, 64]


