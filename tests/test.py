import sys
import os
import unittest
import numpy

from typing import Dict,List, Tuple, Optional, Any

sys.path.insert(0,os.path.abspath(os.path.join(os.path.dirname(__file__),"..")))


class IndexedMinHeap:
    def __init__(self):
        self.heap: List[Tuple[float,int]] = []
        self.position: Dict[int,int] = {}

    def __len__(self)->int:
        return len(self.heap)

    def is_empty(self) ->bool:
        return len(self.heap) == 0

    def contains(self, item_id:int) ->bool:
        return item_id in self.position

    def get_priority(self, item_id: int) -> Optional[float]:
        if item_id in self.position:
            idx = self.position[item_id]
            return self.heap[idx][0]
        return None


    def push(self, item_id: int, priority:float) -> None:
        if item_id in self.position:
            idx = self.position[item_id]
            if priority < self.heap[idx][0]:
                self.heap[idx] = (priority, item_id)
            else: 
                self.heap.append((priority, item_id))
                idx = len(self.heap)-1
                self.position[item_id] = idx
                self.shift_up(idx)

                

    def shift_up(self, idx:int) -> None:
        while idx > 0:
            parent = (idx -1) // 2
            if self.heap[idx][0] < self.heap[parent][0]:
                self.swap(idx,parent)
                idx = parent
            else:
                break

    def swap(self, i:int , j: int):
        item_i = self.heap[i][1]
        item_j = self.heap[j][1]
        self.heap[i], self.heap[j] = self.heap[j], self.heap[i]
        self.position[item_i] = j
        self.position[item_j] = i


class TestIndexedMinHeap(unittest.TestCase):
    def test_heap_ops(self):
        pq = IndexedMinHeap()
