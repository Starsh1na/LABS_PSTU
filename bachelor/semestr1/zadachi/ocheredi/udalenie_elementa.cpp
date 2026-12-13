void Pop(Queue* queue) {
    if (queue->head == nullptr) {
        return;
    }
    Node* temp = queue->head;
    queue->head = temp->next;
    queue->size--;
    delete temp;
    if (queue->head == nullptr) {
        queue->tail = nullptr;
    }
}