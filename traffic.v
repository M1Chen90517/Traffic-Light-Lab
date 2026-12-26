module traffic(input clk,input rst_n,input tick,output reg [5:0] lamps_n,output reg [4:0] remain);
reg ew;
always @(posedge clk or negedge rst_n)
 if(!rst_n) begin ew<=0; remain<=25; end
 else if(tick) begin
  if(remain==1) begin ew<=~ew; remain<=25; end
  else remain<=remain-1'b1;
 end
always @* begin
 if(remain<=3) lamps_n=ew?6'h2b:6'h1d;
 else if(remain<=8 && !remain[0]) lamps_n=ew?6'h3b:6'h1f;
 else lamps_n=ew?6'h33:6'h1e;
end
endmodule
