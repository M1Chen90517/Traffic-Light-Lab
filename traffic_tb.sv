`timescale 1ns/1ps
module traffic_tb;
reg clk=0,rst_n=1,tick=0;
wire [5:0] lamps;
wire [4:0] remain;
integer i,fd,n,expected;
traffic dut(clk,rst_n,tick,lamps,remain);
always #5 clk=~clk;
initial begin
 fd=$fopen("checks.log","w");
 #1 rst_n=0; #8 rst_n=1;
 @(negedge clk);
 $fdisplay(fd,"[TB_MONITOR] start");
 for(i=0;i<500;i=i+1) begin
  n=25-i%25;
  expected=(i%50<25)?32:4;
  if(n<=3) expected=expected+((i%50<25)?2:16);
  else if(n>8 || n%2==1) expected=expected+((i%50<25)?1:8);
  if(remain!==n || lamps!==(63-expected)) begin
   $fdisplay(fd,"[TB_ERROR] %0d",i);$fclose(fd);$finish;
  end
  tick=1; @(negedge clk);tick=0;@(negedge clk);
 end
 $fdisplay(fd,"[TB_DATA] 500 phases checked");
 $fdisplay(fd,"[TB_INFO] Simulation Finished!");
 $fclose(fd);$finish;
end
endmodule
