class Node:
    def __init__(self, data):
        self.data = data
        self.next = None


class SinglyLinkedList:
    def __init__(self):
        self.head = None

    def insert_beginning(self, data):
        new_node = Node(data)
        new_node.next = self.head
        self.head = new_node

    def insert_end(self, data):
        new_node = Node(data)
        if self.head is None:
            self.head = new_node
            return

        current = self.head
        while current.next is not None:
            current = current.next
        current.next = new_node

    def delete_by_value(self, value):
        current = self.head

        if current is not None and current.data == value:
            self.head = current.next
            return True

        previous = None
        while current is not None and current.data != value:
            previous = current
            current = current.next

        if current is None:
            return False

        previous.next = current.next
        return True

    def traverse(self):
        values = []
        current = self.head
        while current is not None:
            values.append(current.data)
            current = current.next
        print(" -> ".join(map(str, values)) if values else "Empty list")


linked_list = SinglyLinkedList()
linked_list.insert_end(10)
linked_list.insert_end(20)
linked_list.insert_beginning(5)
linked_list.traverse()
linked_list.delete_by_value(10)
linked_list.traverse()
