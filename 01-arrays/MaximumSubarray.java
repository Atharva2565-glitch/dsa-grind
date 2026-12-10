/*
 * 002. Maximum Subarray (Medium) — Kadane's algorithm, Java version.
 * Sample: -2 -3 4 -1 -2 1 5 -3 -> Maximum subarray sum: 7
 */
import java.util.Scanner;

public class MaximumSubarray {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        System.out.print("Enter number of elements: ");
        int n = sc.nextInt();
        int[] a = new int[n];
        for (int i = 0; i < n; i++) {
            System.out.print("Element " + (i + 1) + ": ");
            a[i] = sc.nextInt();
        }

        int best = a[0], current = a[0];
        for (int i = 1; i < n; i++) {
            current = Math.max(a[i], current + a[i]);
            best = Math.max(best, current);
        }
        System.out.println("Maximum subarray sum: " + best);
    }
}
