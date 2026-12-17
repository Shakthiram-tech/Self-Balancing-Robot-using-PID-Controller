# Before publishing

1. Review the public report excerpt, presentation and team names with your teammates and faculty.
2. Replace reconstructed firmware with the original project source if you have it, or retain the reference-code attribution.
3. Add actual prototype photographs to `images/` if available. Do not use conceptual illustrations as prototype photographs.
4. Build the firmware on PlatformIO and verify it on the actual board before enabling the motors.
5. Choose a license only with the team's agreement; no license has been selected automatically.

From this directory, create an empty GitHub repository and run:

```bash
git init
git add .
git commit -m "Add self balancing robot design and firmware"
git branch -M main
git remote add origin https://github.com/YOUR_USERNAME/Self-Balancing-Robot-Using-PID.git
git push -u origin main
```

Validation of this package: the five C++ sketches passed a host-side syntax check with minimal Arduino/Wire API stubs. The actual ESP32 PlatformIO toolchain and hardware were not available for a target build or hardware test.
