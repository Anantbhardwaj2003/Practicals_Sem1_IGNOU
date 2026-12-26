original_tuple = (10, 20, 30, 40)
print("Original tuple:", original_tuple)

converted_list = list(original_tuple)
converted_list.append(50)
converted_list.remove(20)
print("Modified list:", converted_list)

converted_tuple = tuple(converted_list)
print("Tuple after conversion:", converted_tuple)
