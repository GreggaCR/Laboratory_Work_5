using Primes;
function generate_prime(length)
    k=1
while true
startt = BigInt(10)^(length-1)
endd = BigInt(10)^length-1
n = rand(startt:endd)

        #k=k+1
if isprime(n)
            # println(k)
return n
end
end
end

function generate_composite(length)
    startt = BigInt(10)^(length-1)
    endd = BigInt(10)^length-1
    while true
        n = rand(startt:endd)
        if !isprime(n) && isodd(n) return n end
    end
end
#Диапозон длины целого числа
kn=200
kk=1000
z=30

open("inputJUL.txt", "w") do f
    for i in 1:z
#генерируем 30 простых чисел

        p_length = rand(kn:kk)
        println(f, generate_prime(p_length))
    end

        for i in 1:(z÷2)
        #нерерируем 15 составных
    
            c_length = rand(kn:kk)
            println(f, generate_composite(c_length))
    end
end
println("числа сохранены в файл inputJUL.txt")