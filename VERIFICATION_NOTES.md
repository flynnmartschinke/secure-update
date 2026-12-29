# Verification notes

Details worth remembering, whether the agent spotted something or I
ran my own tests.

## Step 1: show the header
- My spec was missing the byte order. The agent spotted it, and I had
  it added to the spec.
- The agent wanted to write everything in one script. I got it to
  split the work into separate files so I could review each one.
- The agent added a test for control characters that wasn't in my
  spec.
- I ran my own "evil!" package through the tool. It showed the header
  and said the structure and signature were NOT CHECKED, so it did
  not call a fake package safe.
- Mutation test: I broke the tool on purpose by using > instead of <
  (it needs to be little-endian). 4 of 9 tests failed, as expected.
  I restored the code and all 9 passed.
- The agent spotted that pack refused version 0 but the device
  accepted it. I changed the device to reject it and added a test.

## Who did what
- Claude Code wrote the inspector and its tests.
- I reviewed each change and wrote the version 0 check.
- I used Claude chat for guidance. It suggested reviewing one file at
  a time, the mutation test and rejecting version 0 on the device.
