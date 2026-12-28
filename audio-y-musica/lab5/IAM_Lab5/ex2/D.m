function y = D(x,N)
    % Calculate rectangular window transform (Dirichlet kernel)
    y = sin(N*x/2)./sin(x/2);
    y(find(y~=y))=N; % avoid NaN if x==0
end