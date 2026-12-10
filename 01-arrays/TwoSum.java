/*
 * 001. Two Sum (Easy) — Java version.
 * Sample: n=5, 1 2 3 4 5, target 9 -> Indices: 4 5
 */
import java.util.Scanner;

public class TwoSum {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        System.out.print("Enter number of elements: ");
        int n = sc.nextInt();
        int[] a = new int[n];
        for (int i = 0; i < n; i++) {
            System.out.print("Element " + (i + 1) + ": ");
            a[i] = sc.nextInt();
        }
        System.out.print("Enter target: ");
        int target = sc.nextInt();

        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (a[i] + a[j] == target) {
                    System.out.println("Indices: " + (i + 1) + " " + (j + 1));
                    return;
                }
            }
        }
        System.out.println("No solution");
    }
}
