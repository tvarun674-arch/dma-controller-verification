module dma(input logic clk,reset,start,ack,inject_fault,ready,
 input logic [7:0] src,dst,input logic [8:0] count,input logic [3:0] burst,
 input logic [31:0] rd_data,output logic [31:0] wr_data,
 output logic [7:0] rd_addr,wr_addr,output logic wr_en,busy,irq,error,burst_end);
 logic [8:0] remaining;
 logic [3:0] beat,burst_len;
 assign wr_data=rd_data;
 assign wr_en=busy && ready && !inject_fault;
 assign burst_end=wr_en && ((beat==burst_len-1'b1)||(remaining==9'd1));
 always_ff @(posedge clk) begin
 if(reset) begin busy<=0;irq<=0;error<=0;remaining<=0;beat<=0;burst_len<=0;rd_addr<=0;wr_addr<=0;end
 else begin
 if(ack) irq<=0;
 if(busy) begin
 if(inject_fault) begin busy<=0;error<=1;irq<=1;end
 else if(ready) begin
 if(remaining==9'd1) begin busy<=0;irq<=1;remaining<=0;end
 else begin remaining<=remaining-1'b1;rd_addr<=rd_addr+1'b1;wr_addr<=wr_addr+1'b1;end
 if(burst_end) beat<=0;else beat<=beat+1'b1;
 end
 end else if(start) begin
 irq<=0;error<=0;beat<=0;
 if(count==0 || burst==0 || {2'b0,src}+{1'b0,count}>10'd256 || {2'b0,dst}+{1'b0,count}>10'd256 || (dst>src && {2'b0,dst}<{2'b0,src}+{1'b0,count})) begin error<=1;irq<=1;end
 else begin busy<=1;remaining<=count;burst_len<=burst;rd_addr<=src;wr_addr<=dst;end
 end
 end
 end
endmodule
