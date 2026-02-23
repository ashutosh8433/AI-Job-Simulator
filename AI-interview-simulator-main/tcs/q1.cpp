from collections import deque

def min_operations_bruteforce(shuffled, original):
    """Brute force BFS to find minimum operations"""
    if shuffled == original:
        return 0
    seen = {tuple(shuffled)}
    queue = deque([(shuffled, 0)])
    
    while queue:
        current, steps = queue.popleft()
        n = len(current)
        
        # Try all cut-and-insert possibilities
        for i in range(n):
            for j in range(i, n):  # cut segment current[i:j+1]
                segment = current[i:j+1]
                remaining = current[:i] + current[j+1:]
                
                for k in range(len(remaining) + 1):
                    new_list = remaining[:k] + segment + remaining[k:]
                    t_new = tuple(new_list)
                    
                    if t_new in seen:
                        continue
                    if new_list == original:
                        return steps + 1
                    
                    seen.add(t_new)
                    queue.append((new_list, steps + 1))
    
    return -1  # should never happen

def min_operations_lis(n, shuffled, original):
    """Efficient solution using LIS to find minimum operations"""
    original_pos = {instruction: i for i, instruction in enumerate(original)}
    positions = [original_pos[instruction] for instruction in shuffled]
    
    def find_lis_indices(arr):
        """Find indices of elements in the longest increasing subsequence"""
        n = len(arr)
        if n == 0:
            return set()
        
        dp = []  # stores indices
        parent = [-1] * n
        dp_indices = []
        
        for i in range(n):
            left, right = 0, len(dp)
            while left < right:
                mid = (left + right) // 2
                if arr[dp[mid]] < arr[i]:
                    left = mid + 1
                else:
                    right = mid
            
            if left > 0:
                parent[i] = dp[left - 1]
            
            if left < len(dp):
                dp[left] = i
            else:
                dp.append(i)
            
            if left == len(dp) - 1:
                dp_indices = dp[:]
        
        # Reconstruct LIS indices
        result = []
        if dp_indices:
            idx = dp_indices[-1]
            while idx != -1:
                result.append(idx)
                idx = parent[idx]
        
        return set(result)
    
    # Elements in LIS are already in correct relative order
    lis_indices = find_lis_indices(positions)
    
    # Elements that need to move
    need_move = [i for i in range(n) if i not in lis_indices]
    
    if not need_move:
        return 0
    
    # Count contiguous segments of elements that need to move
    segments = 1
    for i in range(1, len(need_move)):
        if need_move[i] != need_move[i-1] + 1:
            segments += 1
    
    return segments

# Main program
if __name__ == "__main__":
    n = int(input())
    input()  # "shuffled"
    shuffled = [input().strip() for _ in range(n)]
    input()  # "original"
    original = [input().strip() for _ in range(n)]
    
    # Get LIS-based result
    lis_result = min_operations_lis(n, shuffled, original)
    
    # Verify with brute force (for testing purposes)
    brute_result = min_operations_bruteforce(shuffled, original)
    
    print(lis_result)
    
    # Debug output (comment out for submission)
    if lis_result != brute_result:
        print(f"⚠️ Mismatch detected! LIS={lis_result}, Verified={brute_result}", flush=True)
    else:
        print("✅ Verified: LIS result is correct.", flush=True)