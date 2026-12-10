/*
 * 009. Binary Search (Easy) — Java version.
 * Sample: 1 2 3 4 5, target 4 -> Position: 4
 */
import java.util.Scanner;

public class BinarySearch {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        System.out.print("Enter number of elements: ");
        int n = sc.nextInt();
        int[] a = new int[n];
        for (int i = 0; i < n; i++) {
            System.out.print("Element " + (i + 1) + " (ascending): ");
            a[i] = sc.nextInt();
            if (i > 0 && a[i] < a[i - 1]) {
                System.out.println("Array must be sorted in ascending order.");
                return;
            }
        }
        System.out.print("Enter target: ");
        int target = sc.nextInt();

        int low = 0, high = n - 1, found = -1;
        while (low <= high) {
            int mid = low + (high - low) / 2;
            if (a[mid] == target) {
                found = mid;
                high = mid - 1; /* first occurrence */
            } else if (a[mid] < target) {
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }

        if (found >= 0) {
            System.out.println("Position: " + (found + 1));
        } else {
            System.out.println("Position: -1 (not found)");
        }
    }
}
