def priority_preemptive():
    n = int(input("Enter number of processes: "))

    at = list(map(int, input("Enter Arrival Times: ").split()))
    bt = list(map(int, input("Enter Burst Times: ").split()))
    pr = list(map(int, input("Enter Priorities: ").split()))

    if len(at) != n or len(bt) != n or len(pr) != n:
        print("Error: Number of values must equal number of processes")
        return

    for i in range(n):
        if at[i] < 0 or bt[i] <= 0 or pr[i] < 0:
            print("Error: Invalid input values")
            return

    processes = []
    for i in range(n):
        processes.append({
            "pid": i + 1,
            "at": at[i],
            "bt": bt[i],
            "rt": bt[i],
            "pr": pr[i],
            "start": -1,
            "ct": 0
        })

    time = 0
    completed = 0

    while completed < n:
        available = [p for p in processes if p["at"] <= time and p["rt"] > 0]

        if available:
            current = min(available, key=lambda x: x["pr"])

            if current["start"] == -1:
                current["start"] = time

            current["rt"] -= 1
            time += 1

            if current["rt"] == 0:
                current["ct"] = time
                completed += 1
        else:
            time += 1

    print("\nPID\tAT\tBT\tPR\tWT\tTAT\tRT")

    total_wt = total_tat = total_rt = 0

    for p in processes:
        tat = p["ct"] - p["at"]
        wt = tat - p["bt"]
        rt = p["start"] - p["at"]

        total_wt += wt
        total_tat += tat
        total_rt += rt

        print(f"{p['pid']}\t{p['at']}\t{p['bt']}\t{p['pr']}\t{wt}\t{tat}\t{rt}")

    print("\nAverage Waiting Time =", total_wt / n)
    print("Average Turnaround Time =", total_tat / n)
    print("Average Response Time =", total_rt / n)


priority_preemptive()