/*
 * 012. Linked List Cycle (Easy) — Java version, Floyd's algorithm.
 * Sample: 3 2 0 -4, cycle at 2 -> Cycle detected: YES
 */
import java.util.Scanner;

public class LinkedListCycle {
    static class Node {
        int data;
        Node next;
        Node(int data) { this.data = data; }
    }

    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        System.out.print("Enter number of elements: ");
        int n = sc.nextInt();
        Node[] nodes = new Node[n];
        Node head = null, tail = null;
        for (int i = 0; i < n; i++) {
            System.out.print("Element " + (i + 1) + ": ");
            nodes[i] = new Node(sc.nextInt());
            if (head == null) head = tail = nodes[i];
            else { tail.next = nodes[i]; tail = nodes[i]; }
        }
        System.out.print("Cycle position (0 = none, else 1-based index): ");
        int cyclePos = sc.nextInt();
        if (cyclePos > 0) tail.next = nodes[cyclePos - 1];

        Node slow = head, fast = head;
        boolean hasCycle = false;
        while (fast != null && fast.next != null) {
            slow = slow.next;
            fast = fast.next.next;
            if (slow == fast) { hasCycle = true; break; }
        }
        System.out.println("Cycle detected: " + (hasCycle ? "YES" : "NO"));
    }
}
